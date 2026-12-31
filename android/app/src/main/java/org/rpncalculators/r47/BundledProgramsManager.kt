package org.rpncalculators.r47

import android.content.ContentResolver
import android.content.Context
import android.net.Uri
import android.provider.DocumentsContract
import android.util.Log
import java.io.ByteArrayOutputStream
import java.io.InputStream
import java.util.Locale
import java.util.Properties
import java.util.zip.ZipInputStream

object BundledProgramsManager {
    private const val TAG = "R47BundledPrograms"

    const val BUNDLE_ASSET_NAME = "upstream_programs_bundle.zip"
    const val BUNDLE_META_ENTRY = "BUNDLE_META.properties"
    const val PREF_INSTALLED_VERSION = "bundled_programs_installed_version"
    const val PREF_INSTALLED_TREE_URI = "bundled_programs_installed_tree_uri"

    data class BundleMetadata(
        val version: String,
        val programCount: Int,
        val dataCount: Int,
        val fileCount: Int,
    )

    data class BundleEntryTarget(
        val fileType: Int,
        val relativeSegments: List<String>,
        val displayPath: String,
    )

    data class InstallProgress(
        val processedFiles: Int,
        val totalFiles: Int,
        val currentPath: String,
    )

    data class InstallResult(
        val version: String,
        val createdFiles: Int,
        val updatedFiles: Int,
        val unchangedFiles: Int,
        val failedFiles: Int,
    ) {
        val totalSucceeded: Int
            get() = createdFiles + updatedFiles + unchangedFiles
    }

    enum class BundleStatus {
        UNAVAILABLE,
        WORK_DIR_NOT_SET,
        NOT_INSTALLED,
        UPDATE_AVAILABLE,
        UP_TO_DATE,
    }

    fun parseMetadata(propertiesText: String): BundleMetadata? {
        val props = Properties()
        return try {
            props.load(propertiesText.reader())
            val version = props.getProperty("version")?.trim().orEmpty()
            val programCount = props.getProperty("programCount")?.trim()?.toIntOrNull() ?: -1
            val dataCount = props.getProperty("dataCount")?.trim()?.toIntOrNull() ?: -1
            val fileCount = props.getProperty("fileCount")?.trim()?.toIntOrNull() ?: -1
            if (version.isEmpty() || programCount < 0 || dataCount < 0 || fileCount <= 0) {
                null
            } else {
                BundleMetadata(
                    version = version,
                    programCount = programCount,
                    dataCount = dataCount,
                    fileCount = fileCount,
                )
            }
        } catch (_: Exception) {
            null
        }
    }

    fun parseEntryTarget(entryName: String): BundleEntryTarget? {
        if (entryName.isEmpty() || entryName.endsWith("/") || entryName == BUNDLE_META_ENTRY) {
            return null
        }
        val segments = WorkDirectory.parseSafeRelativeSegments(entryName, maxSegments = 6) ?: return null
        if (segments.size < 2) {
            return null
        }
        val fileType = when (segments[0].uppercase(Locale.ROOT)) {
            "PROGRAMS" -> 1
            "DATA" -> 4
            else -> return null
        }
        val relSegments = segments.drop(1)
        return BundleEntryTarget(
            fileType = fileType,
            relativeSegments = relSegments,
            displayPath = segments.joinToString("/"),
        )
    }

    fun mimeTypeForBundledFile(fileName: String): String {
        return when {
            fileName.endsWith(".txt", ignoreCase = true) -> "text/plain"
            else -> "application/octet-stream"
        }
    }

    fun resolveStatus(
        meta: BundleMetadata?,
        workDirUri: String?,
        installedVersion: String?,
        installedTreeUri: String?,
    ): BundleStatus {
        if (meta == null) {
            return BundleStatus.UNAVAILABLE
        }
        if (workDirUri.isNullOrEmpty()) {
            return BundleStatus.WORK_DIR_NOT_SET
        }
        if (installedVersion.isNullOrEmpty() || installedTreeUri != workDirUri) {
            return BundleStatus.NOT_INSTALLED
        }
        if (installedVersion != meta.version) {
            return BundleStatus.UPDATE_AVAILABLE
        }
        return BundleStatus.UP_TO_DATE
    }

    fun formatPreferenceSummary(
        status: BundleStatus,
        meta: BundleMetadata?,
        installedVersion: String?,
    ): String {
        return when (status) {
            BundleStatus.UNAVAILABLE ->
                "Bundled programs archive not included in this build"
            BundleStatus.WORK_DIR_NOT_SET ->
                "Set a Work Directory above first to install bundled programs & data"
            BundleStatus.NOT_INSTALLED ->
                "Install ${meta?.programCount ?: 0} SwissMicros programs & ${meta?.dataCount ?: 0} data tables (${meta?.version.orEmpty()}) to PROGRAMS/ and DATA/"
            BundleStatus.UPDATE_AVAILABLE ->
                "Update available: ${installedVersion.orEmpty()} -> ${meta?.version.orEmpty()} (${meta?.fileCount ?: 0} files)"
            BundleStatus.UP_TO_DATE ->
                "Up to date (${meta?.version.orEmpty()}) - tap to reinstall or repair"
        }
    }

    fun readInstalledVersion(context: Context): String? {
        return context.getSharedPreferences(WorkDirectory.PREFS_NAME, Context.MODE_PRIVATE)
            .getString(PREF_INSTALLED_VERSION, null)
    }

    fun readInstalledTreeUri(context: Context): String? {
        return context.getSharedPreferences(WorkDirectory.PREFS_NAME, Context.MODE_PRIVATE)
            .getString(PREF_INSTALLED_TREE_URI, null)
    }

    fun writeInstalledState(context: Context, version: String, treeUriString: String) {
        context.getSharedPreferences(WorkDirectory.PREFS_NAME, Context.MODE_PRIVATE)
            .edit()
            .putString(PREF_INSTALLED_VERSION, version)
            .putString(PREF_INSTALLED_TREE_URI, treeUriString)
            .apply()
    }

    fun readBundleMetadata(context: Context): BundleMetadata? {
        return try {
            context.assets.open(BUNDLE_ASSET_NAME).use { stream ->
                readBundleMetadataFromStream(stream)
            }
        } catch (error: Exception) {
            Log.w(TAG, "Bundled archive unavailable: ${error.message}")
            null
        }
    }

    fun readBundleMetadataFromStream(inputStream: InputStream): BundleMetadata? {
        ZipInputStream(inputStream).use { zis ->
            while (true) {
                val entry = zis.nextEntry ?: break
                if (entry.name == BUNDLE_META_ENTRY) {
                    val text = zis.readBytes().toString(Charsets.UTF_8)
                    return parseMetadata(text)
                }
            }
        }
        return null
    }

    private data class DirChildEntry(
        val uri: Uri,
        val isDirectory: Boolean,
    )

    private fun queryChildrenMap(
        contentResolver: ContentResolver,
        treeUri: Uri,
        folderUri: Uri,
    ): MutableMap<String, DirChildEntry> {
        val result = HashMap<String, DirChildEntry>()
        val folderDocId = DocumentsContract.getDocumentId(folderUri)
        val childrenUri = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, folderDocId)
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
                val name = cursor.getString(0) ?: continue
                val docId = cursor.getString(1) ?: continue
                val mime = cursor.getString(2)
                val uri = DocumentsContract.buildDocumentUriUsingTree(treeUri, docId)
                result[name.lowercase(Locale.ROOT)] = DirChildEntry(
                    uri = uri,
                    isDirectory = mime == DocumentsContract.Document.MIME_TYPE_DIR,
                )
            }
        }
        return result
    }

    private fun readDocumentBytes(contentResolver: ContentResolver, docUri: Uri): ByteArray? {
        return try {
            contentResolver.openInputStream(docUri)?.use { input ->
                val out = ByteArrayOutputStream()
                input.copyTo(out)
                out.toByteArray()
            }
        } catch (_: Exception) {
            null
        }
    }

    private fun writeDocumentBytes(contentResolver: ContentResolver, docUri: Uri, payload: ByteArray): Boolean {
        val modes = arrayOf("wt", "w")
        for (mode in modes) {
            try {
                contentResolver.openOutputStream(docUri, mode)?.use { out ->
                    out.write(payload)
                    out.flush()
                    return true
                }
            } catch (_: Exception) {
                // Retry with fallback write mode.
            }
        }
        return false
    }

    fun installOrUpdate(
        context: Context,
        treeUriString: String,
        onProgress: ((InstallProgress) -> Unit)? = null,
    ): InstallResult? {
        val meta = readBundleMetadata(context) ?: return null
        val contentResolver = context.contentResolver
        val treeUri = try {
            Uri.parse(treeUriString)
        } catch (error: Exception) {
            Log.e(TAG, "Invalid tree URI: ${error.message}")
            return null
        }

        val programsRoot = WorkDirectory.resolveSubfolder(contentResolver, treeUriString, 1) ?: return null
        val dataRoot = WorkDirectory.resolveSubfolder(contentResolver, treeUriString, 4) ?: return null

        val dirUriCache = HashMap<String, Uri>()
        val childrenCache = HashMap<Uri, MutableMap<String, DirChildEntry>>()
        dirUriCache["1"] = programsRoot
        dirUriCache["4"] = dataRoot

        fun getChildren(dirUri: Uri): MutableMap<String, DirChildEntry> {
            return childrenCache.getOrPut(dirUri) {
                queryChildrenMap(contentResolver, treeUri, dirUri)
            }
        }

        fun resolveOrCreateDir(fileType: Int, parentSegments: List<String>): Uri? {
            var currentKey = fileType.toString()
            var currentUri = dirUriCache[currentKey] ?: return null
            for (segment in parentSegments) {
                currentKey = "$currentKey/${segment.lowercase(Locale.ROOT)}"
                val cached = dirUriCache[currentKey]
                if (cached != null) {
                    currentUri = cached
                    continue
                }
                val children = getChildren(currentUri)
                val existing = children[segment.lowercase(Locale.ROOT)]
                val nextUri = if (existing != null && existing.isDirectory) {
                    existing.uri
                } else {
                    val created = DocumentsContract.createDocument(
                        contentResolver,
                        currentUri,
                        DocumentsContract.Document.MIME_TYPE_DIR,
                        segment,
                    ) ?: return null
                    children[segment.lowercase(Locale.ROOT)] = DirChildEntry(created, isDirectory = true)
                    childrenCache[created] = HashMap()
                    created
                }
                dirUriCache[currentKey] = nextUri
                currentUri = nextUri
            }
            return currentUri
        }

        var createdFiles = 0
        var updatedFiles = 0
        var unchangedFiles = 0
        var failedFiles = 0
        var processed = 0

        context.assets.open(BUNDLE_ASSET_NAME).use { rawStream ->
            ZipInputStream(rawStream).use { zis ->
                while (true) {
                    val entry = zis.nextEntry ?: break
                    val target = parseEntryTarget(entry.name) ?: continue
                    val payload = zis.readBytes()
                    processed++
                    onProgress?.invoke(
                        InstallProgress(
                            processedFiles = processed,
                            totalFiles = meta.fileCount,
                            currentPath = target.displayPath,
                        ),
                    )

                    try {
                        val parentDirUri = resolveOrCreateDir(target.fileType, target.relativeSegments.dropLast(1))
                        if (parentDirUri == null) {
                            failedFiles++
                            continue
                        }
                        val fileName = target.relativeSegments.last()
                        val fileKey = fileName.lowercase(Locale.ROOT)
                        val children = getChildren(parentDirUri)
                        val existing = children[fileKey]
                        if (existing != null && !existing.isDirectory) {
                            val currentBytes = readDocumentBytes(contentResolver, existing.uri)
                            if (currentBytes != null && currentBytes.contentEquals(payload)) {
                                unchangedFiles++
                            } else if (writeDocumentBytes(contentResolver, existing.uri, payload)) {
                                updatedFiles++
                            } else {
                                failedFiles++
                            }
                        } else {
                            val mime = mimeTypeForBundledFile(fileName)
                            val createdUri = DocumentsContract.createDocument(
                                contentResolver,
                                parentDirUri,
                                mime,
                                fileName,
                            ) ?: DocumentsContract.createDocument(
                                contentResolver,
                                parentDirUri,
                                "application/octet-stream",
                                fileName,
                            )
                            if (createdUri != null && writeDocumentBytes(contentResolver, createdUri, payload)) {
                                children[fileKey] = DirChildEntry(createdUri, isDirectory = false)
                                createdFiles++
                            } else {
                                failedFiles++
                            }
                        }
                    } catch (error: Exception) {
                        Log.e(TAG, "Failed extracting ${target.displayPath}: ${error.message}")
                        failedFiles++
                    }
                }
            }
        }

        WorkDirectory.clearDocumentUriCache()
        if (failedFiles == 0 && processed > 0) {
            writeInstalledState(context, meta.version, treeUriString)
        }

        return InstallResult(
            version = meta.version,
            createdFiles = createdFiles,
            updatedFiles = updatedFiles,
            unchangedFiles = unchangedFiles,
            failedFiles = failedFiles,
        )
    }
}
