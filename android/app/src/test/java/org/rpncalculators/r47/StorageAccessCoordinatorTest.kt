package org.rpncalculators.r47

import android.content.Intent
import android.net.Uri
import android.provider.DocumentsContract
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertNull
import org.junit.Assert.assertTrue
import org.junit.Test
import org.junit.runner.RunWith
import org.robolectric.RobolectricTestRunner
import org.robolectric.annotation.Config

@RunWith(RobolectricTestRunner::class)
@Config(sdk = [34])
class StorageAccessCoordinatorTest {

    @Test
    fun testBuildLoadIntentAllowsAllOpenableFilesWithoutExtraMimeFilter() {
        val initialUri = Uri.parse("content://com.android.externalstorage.documents/tree/primary%3AR47/document/primary%3AR47%2FSAVFILES")
        val intent = StorageAccessCoordinator.buildLoadIntent(initialUri)

        assertEquals(Intent.ACTION_OPEN_DOCUMENT, intent.action)
        assertTrue(intent.hasCategory(Intent.CATEGORY_OPENABLE))
        assertEquals("*/*", intent.type)
        assertFalse(
            "EXTRA_MIME_TYPES overrides */* in modern Android DocumentsUI and greys out .sav/.p47/.s47/.d47 files",
            intent.hasExtra(Intent.EXTRA_MIME_TYPES),
        )
        assertNull(intent.getStringArrayExtra(Intent.EXTRA_MIME_TYPES))
        assertEquals(
            initialUri,
            @Suppress("DEPRECATION") intent.getParcelableExtra<Uri>(DocumentsContract.EXTRA_INITIAL_URI),
        )
    }

    @Test
    fun testBuildLoadIntentOmitsInitialUriWhenNull() {
        val intent = StorageAccessCoordinator.buildLoadIntent(null)

        assertEquals(Intent.ACTION_OPEN_DOCUMENT, intent.action)
        assertEquals("*/*", intent.type)
        assertFalse(intent.hasExtra(Intent.EXTRA_MIME_TYPES))
        assertFalse(intent.hasExtra(DocumentsContract.EXTRA_INITIAL_URI))
    }

    @Test
    fun testBuildSaveIntentSetsExpectedMimeTypesAndTitle() {
        val initialUri = Uri.parse("content://com.android.externalstorage.documents/tree/primary%3AR47/document/primary%3AR47%2FPROGRAMS")

        val savIntent = StorageAccessCoordinator.buildSaveIntent("R47_backup.sav", initialUri)
        assertEquals(Intent.ACTION_CREATE_DOCUMENT, savIntent.action)
        assertTrue(savIntent.hasCategory(Intent.CATEGORY_OPENABLE))
        assertEquals("application/octet-stream", savIntent.type)
        assertEquals("R47_backup.sav", savIntent.getStringExtra(Intent.EXTRA_TITLE))
        assertEquals(
            initialUri,
            @Suppress("DEPRECATION") savIntent.getParcelableExtra<Uri>(DocumentsContract.EXTRA_INITIAL_URI),
        )

        assertEquals("image/bmp", StorageAccessCoordinator.buildSaveIntent("SNAP_20261226.BMP", null).type)
        assertEquals("application/rtf", StorageAccessCoordinator.buildSaveIntent("MYPROG.rtf", null).type)
        assertEquals("application/octet-stream", StorageAccessCoordinator.buildSaveIntent("MYPROG.p47", null).type)
        assertEquals("application/octet-stream", StorageAccessCoordinator.buildSaveIntent("state.s47", null).type)
        assertEquals("application/octet-stream", StorageAccessCoordinator.buildSaveIntent("data.d47", null).type)
        assertEquals("*/*", StorageAccessCoordinator.buildSaveIntent("notes.txt", null).type)
    }
}
