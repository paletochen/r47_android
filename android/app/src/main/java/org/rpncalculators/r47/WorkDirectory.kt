package org.rpncalculators.r47

import android.content.ContentResolver
import android.content.Context
import android.net.Uri
import android.provider.DocumentsContract
import android.util.Log

import java.io.File
import java.util.concurrent.ConcurrentHashMap

object WorkDirectory {
    private const val TAG = "R47WorkDir"

    const val PREFS_NAME = SlotStore.APP_PREFS_NAME
    const val KEY_TREE_URI = "work_directory_uri"

    private val documentUriCache = ConcurrentHashMap<String, Uri>()

    fun readTreeUriString(context: Context): String? {
        return context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .getString(KEY_TREE_URI, null)
    }

    fun writeTreeUriString(context: Context, uri: Uri) {
        context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .edit()
            .putString(KEY_TREE_URI, uri.toString())
            .apply()
    }

    fun formatDisplayPath(uriPath: String?): String {
        if (uriPath == null) {
            return "Select a folder"
        }

        return uriPath.replaceFirst("^/tree/.*?:".toRegex(), "/")
    }

    fun isAccessible(contentResolver: ContentResolver, treeUriString: String?): Boolean {
        if (treeUriString.isNullOrEmpty()) {
            return false
        }

        val treeUri = try {
            Uri.parse(treeUriString)
        } catch (error: Exception) {
            Log.w(TAG, "Invalid work directory URI: ${error.message}")
            return false
        }

        return try {
            val hasPermission = contentResolver.persistedUriPermissions.any {
                it.uri == treeUri && it.isWritePermission
            }
            if (!hasPermission) {
                return false
            }

            val documentId = DocumentsContract.getTreeDocumentId(treeUri)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, documentId)
            contentResolver.query(
                childrenUri,
                arrayOf(DocumentsContract.Document.COLUMN_DOCUMENT_ID),
                null,
                null,
                null
            )?.use {
                true
            } ?: false
        } catch (error: Exception) {
            Log.w(TAG, "Work directory validation failed: ${error.message}")
            false
        }
    }

    const val KEY_PENDING_AUTOLOAD = "pending_autoload_autosave"
    const val KEY_PENDING_LOAD_TEST_PGMS = "pending_load_test_pgms"
    const val TEST_PGMS_FILENAME = "testPgms.bin"

    enum class PendingInitAction {
        NONE,
        LOAD_AUTO_SAVE,
        LOAD_TEST_PGMS,
    }

    fun resolvePendingInitAction(pendingAutoLoad: Boolean, pendingLoadTestPgms: Boolean): PendingInitAction {
        return when {
            pendingAutoLoad -> PendingInitAction.LOAD_AUTO_SAVE
            pendingLoadTestPgms -> PendingInitAction.LOAD_TEST_PGMS
            else -> PendingInitAction.NONE
        }
    }

    fun setPendingAutoLoad(context: Context, pending: Boolean) {
        val editor = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .edit()
            .putBoolean(KEY_PENDING_AUTOLOAD, pending)
        if (pending) {
            editor.putBoolean(KEY_PENDING_LOAD_TEST_PGMS, false)
        }
        editor.apply()
    }

    fun consumePendingAutoLoad(context: Context): Boolean {
        val prefs = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
        val pending = prefs.getBoolean(KEY_PENDING_AUTOLOAD, false)
        if (pending) {
            prefs.edit().putBoolean(KEY_PENDING_AUTOLOAD, false).apply()
        }
        return pending
    }

    fun setPendingLoadTestPgms(context: Context, pending: Boolean) {
        val editor = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
            .edit()
            .putBoolean(KEY_PENDING_LOAD_TEST_PGMS, pending)
        if (pending) {
            editor.putBoolean(KEY_PENDING_AUTOLOAD, false)
        }
        editor.apply()
    }

    fun consumePendingLoadTestPgms(context: Context): Boolean {
        val prefs = context.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)
        val pending = prefs.getBoolean(KEY_PENDING_LOAD_TEST_PGMS, false)
        if (pending) {
            prefs.edit().putBoolean(KEY_PENDING_LOAD_TEST_PGMS, false).apply()
        }
        return pending
    }

    fun syncBundledTestPrograms(context: Context): Boolean {
        val destFile = File(context.filesDir, TEST_PGMS_FILENAME)
        val tempFile = File(context.filesDir, "$TEST_PGMS_FILENAME.tmp")
        return try {
            context.assets.open(TEST_PGMS_FILENAME).use { input ->
                tempFile.outputStream().use { output ->
                    input.copyTo(output)
                }
            }
            if (!tempFile.renameTo(destFile)) {
                tempFile.copyTo(destFile, overwrite = true)
                tempFile.delete()
            }
            true
        } catch (error: Exception) {
            tempFile.delete()
            Log.w(TAG, "Failed to sync bundled $TEST_PGMS_FILENAME: ${error.message}")
            false
        }
    }

    fun ensureAllSubfolders(context: Context, treeUriString: String? = readTreeUriString(context)) {
        if (treeUriString.isNullOrEmpty()) {
            return
        }
        val contentResolver = context.contentResolver
        for (type in 0..5) {
            try {
                resolveSubfolder(contentResolver, treeUriString, type)
            } catch (error: Exception) {
                Log.e(TAG, "Failed ensuring subfolder for type $type", error)
            }
        }
    }

    fun findAutoSaveFile(contentResolver: ContentResolver, treeUriString: String?): String? {
        if (treeUriString.isNullOrEmpty()) {
            return null
        }
        return try {
            val folderUri = resolveSubfolder(contentResolver, treeUriString, 2) ?: return null
            val treeUri = Uri.parse(treeUriString)
            val folderDocId = DocumentsContract.getDocumentId(folderUri)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, folderDocId)

            var foundName: String? = null
            contentResolver.query(
                childrenUri,
                arrayOf(DocumentsContract.Document.COLUMN_DISPLAY_NAME),
                null,
                null,
                null,
            )?.use { cursor ->
                while (cursor.moveToNext()) {
                    val name = cursor.getString(0)
                    if (name.equals("R47auto.sav", ignoreCase = true)) {
                        foundName = "R47auto.sav"
                        break
                    } else if (name.equals("C47auto.sav", ignoreCase = true) && foundName == null) {
                        foundName = "C47auto.sav"
                    }
                }
            }
            foundName
        } catch (error: Exception) {
            Log.e(TAG, "Failed finding auto-save file in SAVFILES", error)
            null
        }
    }

    fun resolveSubfolder(
        contentResolver: ContentResolver,
        treeUriString: String?,
        fileType: Int,
    ): Uri? {
        if (treeUriString.isNullOrEmpty()) {
            return null
        }

        val treeUri = try {
            Uri.parse(treeUriString)
        } catch (error: Exception) {
            Log.e(TAG, "Invalid work directory URI", error)
            return null
        }

        val subfolderName = subfolderNameFor(fileType) ?: return treeUri

        return try {
            val rootDocId = DocumentsContract.getTreeDocumentId(treeUri)
            val rootDocumentUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, rootDocId)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, rootDocId)
            var folderUri: Uri? = null

            contentResolver.query(
                childrenUri,
                arrayOf(
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                ),
                null,
                null,
                null,
            )?.use { cursor ->
                while (cursor.moveToNext()) {
                    val name = cursor.getString(0)
                    if (name.equals(subfolderName, ignoreCase = true) ||
                        (fileType == 2 && name.equals("SAVEFILES", ignoreCase = true))) {
                        folderUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, cursor.getString(1))
                        break
                    }
                }
            }

            if (folderUri == null) {
                folderUri = DocumentsContract.createDocument(
                    contentResolver,
                    rootDocumentUri,
                    DocumentsContract.Document.MIME_TYPE_DIR,
                    subfolderName,
                )
            }

            folderUri ?: treeUri
        } catch (error: Exception) {
            Log.e(TAG, "Error resolving subfolder $subfolderName", error)
            treeUri
        }
    }

    private fun subfolderNameFor(fileType: Int): String? {
        return when (fileType) {
            0 -> "STATE"
            1 -> "PROGRAMS"
            2 -> "SAVFILES"
            3 -> "SCREENS"
            4 -> "DATA"
            5 -> "PRINT"
            else -> null
        }
    }

    fun clearDocumentUriCache() {
        documentUriCache.clear()
    }

    fun parseSafeRelativeSegments(fileName: String, maxSegments: Int = 4): List<String>? {
        if (fileName.isEmpty() || fileName.startsWith("/") || fileName.endsWith("/")) {
            return null
        }
        val segments = fileName.split('/')
        if (segments.isEmpty() || segments.size > maxSegments) {
            return null
        }
        for (segment in segments) {
            if (segment.isEmpty() || segment == "." || segment == "..") {
                return null
            }
            for (ch in segment) {
                if (ch == '\\' || ch.code < 0x20 || ch.code == 0x7f) {
                    return null
                }
            }
        }
        return segments
    }

    private fun resolveNestedParentFolder(
        contentResolver: ContentResolver,
        treeUri: Uri,
        baseFolderUri: Uri,
        parentSegments: List<String>,
        createMissing: Boolean,
    ): Uri? {
        var currentUri = baseFolderUri
        for (segment in parentSegments) {
            val folderDocId = DocumentsContract.getDocumentId(currentUri)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, folderDocId)
            var nextUri: Uri? = null
            contentResolver.query(
                childrenUri,
                arrayOf(
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                    DocumentsContract.Document.COLUMN_MIME_TYPE,
                ),
                null,
                null,
                null,
            )?.use { cursor ->
                while (cursor.moveToNext()) {
                    if (cursor.getString(0).equals(segment, ignoreCase = true) &&
                        cursor.getString(2) == DocumentsContract.Document.MIME_TYPE_DIR
                    ) {
                        nextUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, cursor.getString(1))
                        break
                    }
                }
            }
            if (nextUri == null) {
                if (!createMissing) {
                    return null
                }
                nextUri = DocumentsContract.createDocument(
                    contentResolver,
                    currentUri,
                    DocumentsContract.Document.MIME_TYPE_DIR,
                    segment,
                ) ?: return null
            }
            currentUri = nextUri!!
        }
        return currentUri
    }

    fun openDirectDocumentFd(
        contentResolver: ContentResolver,
        treeUriString: String?,
        fileType: Int,
        fileName: String,
        mode: String,
    ): Int {
        if (treeUriString.isNullOrEmpty()) {
            return -1
        }
        val pathSegments = parseSafeRelativeSegments(fileName) ?: return -1
        val leafName = pathSegments.last()

        return try {
            val cacheKey = "$treeUriString|$fileType|$fileName"
            var docUri: Uri? = documentUriCache[cacheKey]

            if (docUri != null) {
                val cachedPfd = try {
                    contentResolver.openFileDescriptor(docUri!!, mode) ?: run {
                        if (mode == "wt") contentResolver.openFileDescriptor(docUri!!, "w") else null
                    }
                } catch (_: Exception) {
                    if (mode == "wt") {
                        try { contentResolver.openFileDescriptor(docUri!!, "w") } catch (_: Exception) { null }
                    } else null
                }
                if (cachedPfd != null) {
                    val fd = cachedPfd.detachFd()
                    Log.i(TAG, "openDirectDocumentFd: opened cached $fileName with fd $fd (fileType=$fileType, mode=$mode)")
                    return fd
                }
                Log.w(TAG, "openDirectDocumentFd: cached URI stale for $fileName, resolving fresh")
                documentUriCache.remove(cacheKey)
                docUri = null
            }

            val baseFolderUri = resolveSubfolder(contentResolver, treeUriString, fileType) ?: return -1
            val treeUri = Uri.parse(treeUriString)
            val folderUri = resolveNestedParentFolder(
                contentResolver = contentResolver,
                treeUri = treeUri,
                baseFolderUri = baseFolderUri,
                parentSegments = pathSegments.dropLast(1),
                createMissing = mode.contains("w"),
            ) ?: return -1
            val folderDocId = DocumentsContract.getDocumentId(folderUri)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, folderDocId)

            contentResolver.query(
                childrenUri,
                arrayOf(
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                ),
                null,
                null,
                null,
            )?.use { cursor ->
                while (cursor.moveToNext()) {
                    if (cursor.getString(0).equals(leafName, ignoreCase = true)) {
                        docUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, cursor.getString(1))
                        break
                    }
                }
            }

            if (docUri == null) {
                if (!mode.contains("w")) {
                    return -1
                }
                val mimeType = when {
                    leafName.endsWith(".txt", ignoreCase = true) -> "text/plain"
                    leafName.endsWith(".sav", ignoreCase = true) -> "application/octet-stream"
                    leafName.endsWith(".tsv", ignoreCase = true) -> "text/tab-separated-values"
                    leafName.endsWith(".csv", ignoreCase = true) -> "text/comma-separated-values"
                    else -> "application/octet-stream"
                }
                docUri = DocumentsContract.createDocument(
                    contentResolver,
                    folderUri,
                    mimeType,
                    leafName,
                ) ?: DocumentsContract.createDocument(
                    contentResolver,
                    folderUri,
                    "text/plain",
                    leafName,
                ) ?: return -1
            }

            documentUriCache[cacheKey] = docUri!!

            val pfd = try {
                contentResolver.openFileDescriptor(docUri!!, mode) ?: run {
                    if (mode == "wt") contentResolver.openFileDescriptor(docUri!!, "w") else null
                }
            } catch (error: Exception) {
                if (mode == "wt") {
                    contentResolver.openFileDescriptor(docUri!!, "w")
                } else {
                    throw error
                }
            } ?: run {
                documentUriCache.remove(cacheKey)
                Log.e(TAG, "openDirectDocumentFd: openFileDescriptor returned null for $fileName (mode=$mode)")
                return -1
            }
            val fd = pfd.detachFd()
            Log.i(TAG, "openDirectDocumentFd: opened $fileName with fd $fd (fileType=$fileType, mode=$mode)")
            fd
        } catch (error: Exception) {
            val cacheKey = "$treeUriString|$fileType|$fileName"
            documentUriCache.remove(cacheKey)
            Log.e(TAG, "Failed openDirectDocumentFd for $fileName (fileType=$fileType, mode=$mode)", error)
            -1
        }
    }

    fun deleteDirectDocument(
        contentResolver: ContentResolver,
        treeUriString: String?,
        fileType: Int,
        fileName: String,
    ): Boolean {
        if (treeUriString.isNullOrEmpty()) {
            return false
        }

        val cacheKey = "$treeUriString|$fileType|$fileName"
        documentUriCache.remove(cacheKey)

        return try {
            val folderUri = resolveSubfolder(contentResolver, treeUriString, fileType) ?: return false
            val treeUri = Uri.parse(treeUriString)
            val folderDocId = DocumentsContract.getDocumentId(folderUri)
            val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, folderDocId)

            var docUri: Uri? = null
            contentResolver.query(
                childrenUri,
                arrayOf(
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                ),
                null,
                null,
                null,
            )?.use { cursor ->
                while (cursor.moveToNext()) {
                    if (cursor.getString(0).equals(fileName, ignoreCase = true)) {
                        docUri = DocumentsContract.buildDocumentUriUsingTree(treeUri, cursor.getString(1))
                        break
                    }
                }
            }

            if (docUri != null) {
                DocumentsContract.deleteDocument(contentResolver, docUri!!)
            } else {
                false
            }
        } catch (error: Exception) {
            Log.e(TAG, "Failed deleteDirectDocument for $fileName in fileType=$fileType", error)
            false
        }
    }
}