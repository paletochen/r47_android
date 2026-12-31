package org.rpncalculators.r47

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertNull
import org.junit.Assert.assertTrue
import org.junit.Test
import java.io.ByteArrayInputStream
import java.io.ByteArrayOutputStream
import java.util.zip.ZipEntry
import java.util.zip.ZipOutputStream

class BundledProgramsManagerTest {

    @Test
    fun testParseMetadataValidAndInvalid() {
        val meta = BundledProgramsManager.parseMetadata(
            "version=dc69602d\nprogramCount=74\ndataCount=6\nfileCount=155\n",
        )
        assertNotNull(meta)
        assertEquals("dc69602d", meta!!.version)
        assertEquals(74, meta.programCount)
        assertEquals(6, meta.dataCount)
        assertEquals(155, meta.fileCount)

        assertNull(BundledProgramsManager.parseMetadata("programCount=74\ndataCount=6\nfileCount=155\n"))
        assertNull(BundledProgramsManager.parseMetadata("version=dc69602d\nprogramCount=74\ndataCount=6\nfileCount=0\n"))
        assertNull(BundledProgramsManager.parseMetadata("version=\nprogramCount=74\ndataCount=6\nfileCount=10\n"))
    }

    @Test
    fun testReadBundleMetadataFromZipStream() {
        val baos = ByteArrayOutputStream()
        ZipOutputStream(baos).use { zos ->
            zos.putNextEntry(ZipEntry("PROGRAMS/ALMA47/ALMA47.p47"))
            zos.write(byteArrayOf(1, 2, 3))
            zos.closeEntry()

            zos.putNextEntry(ZipEntry(BundledProgramsManager.BUNDLE_META_ENTRY))
            zos.write("version=dc69602d\nprogramCount=74\ndataCount=6\nfileCount=155\n".toByteArray(Charsets.UTF_8))
            zos.closeEntry()
        }

        val parsed = BundledProgramsManager.readBundleMetadataFromStream(ByteArrayInputStream(baos.toByteArray()))
        assertNotNull(parsed)
        assertEquals("dc69602d", parsed!!.version)
        assertEquals(155, parsed.fileCount)
    }

    @Test
    fun testParseEntryTargetRoutesAndBlocksZipSlip() {
        val alma = BundledProgramsManager.parseEntryTarget("PROGRAMS/ALMA47/ALMA47.p47")
        assertNotNull(alma)
        assertEquals(1, alma!!.fileType)
        assertEquals(listOf("ALMA47", "ALMA47.p47"), alma.relativeSegments)
        assertEquals("PROGRAMS/ALMA47/ALMA47.p47", alma.displayPath)

        val examples = BundledProgramsManager.parseEntryTarget("PROGRAMS/EXAMPLES.txt")
        assertNotNull(examples)
        assertEquals(1, examples!!.fileType)
        assertEquals(listOf("EXAMPLES.txt"), examples.relativeSegments)

        val data = BundledProgramsManager.parseEntryTarget("DATA/ALC2026.d47")
        assertNotNull(data)
        assertEquals(4, data!!.fileType)
        assertEquals(listOf("ALC2026.d47"), data.relativeSegments)

        assertNull(BundledProgramsManager.parseEntryTarget(BundledProgramsManager.BUNDLE_META_ENTRY))
        assertNull(BundledProgramsManager.parseEntryTarget("PROGRAMS/ALMA47/"))
        assertNull(BundledProgramsManager.parseEntryTarget("PROGRAMS/../evil.p47"))
        assertNull(BundledProgramsManager.parseEntryTarget("../PROGRAMS/evil.p47"))
        assertNull(BundledProgramsManager.parseEntryTarget("STATE/foo.s47"))
        assertNull(BundledProgramsManager.parseEntryTarget("PROGRAMS"))
        assertNull(BundledProgramsManager.parseEntryTarget("PROGRAMS/sub\\evil.p47"))
    }

    @Test
    fun testMimeTypesAvoidAppendingTxtToP47u() {
        assertEquals("text/plain", BundledProgramsManager.mimeTypeForBundledFile("EXAMPLES.txt"))
        assertEquals("application/octet-stream", BundledProgramsManager.mimeTypeForBundledFile("ALMA47.p47u"))
        assertEquals("application/octet-stream", BundledProgramsManager.mimeTypeForBundledFile("ALMA47.p47"))
        assertEquals("application/octet-stream", BundledProgramsManager.mimeTypeForBundledFile("ALC2026.d47"))
    }

    @Test
    fun testResolveStatusAndSummaries() {
        val meta = BundledProgramsManager.BundleMetadata(
            version = "dc69602d",
            programCount = 74,
            dataCount = 6,
            fileCount = 155,
        )

        assertEquals(
            BundledProgramsManager.BundleStatus.UNAVAILABLE,
            BundledProgramsManager.resolveStatus(null, "content://tree/1", null, null),
        )
        assertEquals(
            BundledProgramsManager.BundleStatus.WORK_DIR_NOT_SET,
            BundledProgramsManager.resolveStatus(meta, null, null, null),
        )
        assertEquals(
            BundledProgramsManager.BundleStatus.NOT_INSTALLED,
            BundledProgramsManager.resolveStatus(meta, "content://tree/1", null, null),
        )
        assertEquals(
            BundledProgramsManager.BundleStatus.NOT_INSTALLED,
            BundledProgramsManager.resolveStatus(meta, "content://tree/2", "dc69602d", "content://tree/1"),
        )
        assertEquals(
            BundledProgramsManager.BundleStatus.UPDATE_AVAILABLE,
            BundledProgramsManager.resolveStatus(meta, "content://tree/1", "97042540", "content://tree/1"),
        )
        assertEquals(
            BundledProgramsManager.BundleStatus.UP_TO_DATE,
            BundledProgramsManager.resolveStatus(meta, "content://tree/1", "dc69602d", "content://tree/1"),
        )

        val updateSummary = BundledProgramsManager.formatPreferenceSummary(
            BundledProgramsManager.BundleStatus.UPDATE_AVAILABLE,
            meta,
            "97042540",
        )
        assertTrue(updateSummary.contains("97042540 -> dc69602d"))
        assertTrue(updateSummary.contains("155 files"))
    }
}
