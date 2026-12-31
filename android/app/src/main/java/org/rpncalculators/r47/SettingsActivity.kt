package org.rpncalculators.r47

import android.graphics.Typeface
import android.content.Context
import android.content.Intent
import android.net.Uri
import android.os.Bundle
import android.widget.ScrollView
import android.widget.TextView
import androidx.activity.result.contract.ActivityResultContracts
import androidx.appcompat.app.AppCompatActivity
import androidx.preference.Preference
import androidx.preference.PreferenceFragmentCompat
import com.google.android.gms.oss.licenses.OssLicensesMenuActivity
import com.google.android.material.dialog.MaterialAlertDialogBuilder
import java.io.IOException

class SettingsActivity : AppCompatActivity() {

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.settings_activity)
        
        val backButton = findViewById<android.widget.ImageButton>(R.id.back_button)
        backButton.setOnClickListener {
            onBackPressed()
        }
        
        if (savedInstanceState == null) {
            supportFragmentManager
                .beginTransaction()
                .replace(R.id.settings, SettingsFragment())
                .commit()
        }


    }

    override fun onSupportNavigateUp(): Boolean {
        finish()
        return true
    }
}

class SettingsFragment : PreferenceFragmentCompat() {

    private var activeProgressDialog: androidx.appcompat.app.AlertDialog? = null

    override fun onDestroyView() {
        activeProgressDialog?.dismiss()
        activeProgressDialog = null
        super.onDestroyView()
    }

    private fun openUrl(url: String) {
        startActivity(Intent(Intent.ACTION_VIEW, Uri.parse(url)))
    }

    private fun showGplLicenseDialog() {
        val context = requireContext()
        val licenseText = try {
            context.assets.open("COPYING").bufferedReader().use { it.readText() }
        } catch (e: IOException) {
            MaterialAlertDialogBuilder(context)
                .setTitle(R.string.about_gpl_license_title)
                .setMessage(R.string.gpl_license_missing_message)
                .setPositiveButton(R.string.gpl_license_dialog_close, null)
                .show()
            return
        }

        val density = resources.displayMetrics.density
        val horizontalPadding = (24 * density).toInt()
        val verticalPadding = (16 * density).toInt()
        val licenseView = TextView(context).apply {
            text = buildString {
                append(getString(R.string.gpl_license_dialog_intro))
                append("\n\n")
                append(licenseText)
            }
            typeface = Typeface.MONOSPACE
            textSize = 14f
            setLineSpacing(0f, 1.1f)
            setTextIsSelectable(true)
            setPadding(horizontalPadding, verticalPadding, horizontalPadding, verticalPadding)
        }
        val scrollView = ScrollView(context).apply {
            addView(licenseView)
        }

        MaterialAlertDialogBuilder(context)
            .setTitle(R.string.about_gpl_license_title)
            .setView(scrollView)
            .setPositiveButton(R.string.gpl_license_dialog_close, null)
            .setNeutralButton(R.string.gpl_license_dialog_source_button) { _, _ ->
                openUrl(getString(R.string.android_source_repository_url))
            }
            .show()
    }

    private val treeLauncher = registerForActivityResult(ActivityResultContracts.OpenDocumentTree()) { uri ->
        if (uri != null) {
            val contentResolver = requireContext().contentResolver
            contentResolver.takePersistableUriPermission(
                uri,
                Intent.FLAG_GRANT_READ_URI_PERMISSION or Intent.FLAG_GRANT_WRITE_URI_PERMISSION
            )
            WorkDirectory.writeTreeUriString(requireContext(), uri)
            
            val displayPath = WorkDirectory.formatDisplayPath(uri.path)
            findPreference<Preference>("work_directory")?.summary = displayPath
            
            // Ensure all subfolders (STATE, PROGRAMS, SAVFILES, SCREENS, DATA, PRINT) exist
            WorkDirectory.ensureAllSubfolders(requireContext(), uri.toString())
            refreshBundledProgramsPreference()

            // Check if R47auto.sav (or C47auto.sav) exists in SAVFILES
            val autoFile = WorkDirectory.findAutoSaveFile(contentResolver, uri.toString())
            if (autoFile != null) {
                MaterialAlertDialogBuilder(requireContext())
                    .setTitle("Work Directory Set")
                    .setMessage(
                        "Folder selected: $displayPath\n" +
                            "Subfolders (STATE, PROGRAMS, SAVFILES, SCREENS, DATA, PRINT) created.\n\n" +
                            "Found $autoFile in SAVFILES. Choose how to initialize calculator memory:"
                    )
                    .setPositiveButton("Load $autoFile") { _, _ ->
                        WorkDirectory.setPendingAutoLoad(requireContext(), true)
                        requireActivity().finish()
                    }
                    .setNeutralButton("Load Sample Programs") { _, _ ->
                        WorkDirectory.setPendingLoadTestPgms(requireContext(), true)
                        requireActivity().finish()
                    }
                    .setNegativeButton("Keep Current State", null)
                    .show()
            } else {
                MaterialAlertDialogBuilder(requireContext())
                    .setTitle("Work Directory Set")
                    .setMessage(
                        "Folder selected: $displayPath\n" +
                            "Subfolders (STATE, PROGRAMS, SAVFILES, SCREENS, DATA, PRINT) created.\n\n" +
                            "You can also load the bundled SwissMicros sample programs (testPgms) now or anytime from Developer Tools."
                    )
                    .setPositiveButton("OK", null)
                    .setNeutralButton("Load Sample Programs") { _, _ ->
                        WorkDirectory.setPendingLoadTestPgms(requireContext(), true)
                        requireActivity().finish()
                    }
                    .show()
            }
        }
    }

    private val pdfLauncher = registerForActivityResult(ActivityResultContracts.GetContent()) { uri ->

        if (uri != null) {

            val intent = Intent(Intent.ACTION_VIEW).apply {

                setDataAndType(uri, "application/pdf")

                addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION)

            }

            try {

                startActivity(intent)

            } catch (e: Exception) {

                MaterialAlertDialogBuilder(requireContext())

                    .setTitle("No PDF Viewer")

                    .setMessage("No application found to open PDF files.")

                    .setPositiveButton("OK", null)

                    .show()

            }

        }

    }



    override fun onCreatePreferences(savedInstanceState: Bundle?, rootKey: String?) {
        preferenceManager.sharedPreferencesName = WorkDirectory.PREFS_NAME
        setPreferencesFromResource(R.xml.root_preferences, rootKey)

        // Automatic trigger if coming from validation Snackbar
        if (requireActivity().intent.getBooleanExtra("trigger_work_dir_picker", false)) {
            treeLauncher.launch(null)
        }

        val currentUriStr = WorkDirectory.readTreeUriString(requireContext())
        if (currentUriStr != null) {
            try {
                val uri = Uri.parse(currentUriStr)
                findPreference<Preference>("work_directory")?.summary = WorkDirectory.formatDisplayPath(uri.path)
            } catch (e: Exception) {
                findPreference<Preference>("work_directory")?.summary = "Select a folder"
            }
        }

        findPreference<Preference>("work_directory")?.setOnPreferenceClickListener {
            treeLauncher.launch(null)
            true
        }

        refreshBundledProgramsPreference()
        findPreference<Preference>("install_bundled_programs")?.setOnPreferenceClickListener {
            handleInstallBundledProgramsClick()
            true
        }

        findPreference<Preference>("load_test_pgms")?.setOnPreferenceClickListener {
            MaterialAlertDialogBuilder(requireContext())
                .setTitle("Load Sample Programs (testPgms)")
                .setMessage(
                    "Replace all programs in the current calculator slot with the bundled SwissMicros sample programs?\n\n" +
                        "Note: Your app settings, stack, registers, variables, other slots, and Work Directory files (including R47auto.sav) will NOT be affected. " +
                        "Any XEQ custom key assignments to deleted programs will be cleared."
                )
                .setPositiveButton("Load") { _, _ ->
                    WorkDirectory.setPendingLoadTestPgms(requireContext(), true)
                    requireActivity().finish()
                }
                .setNegativeButton("Cancel", null)
                .show()
            true
        }

        findPreference<Preference>("factory_reset")?.setOnPreferenceClickListener {
            MaterialAlertDialogBuilder(requireContext())
                .setTitle("Confirm Reset")
                .setMessage("Wipe all internal data and restart app?\n\nNote: This will NOT delete any files in your selected Work Directory (STATE, PROGRAMS, etc.).")
                .setPositiveButton("Reset") { _, _ ->
                    // 1. Clear SharedPreferences in memory first
                    requireContext().getSharedPreferences(SlotStore.APP_PREFS_NAME, Context.MODE_PRIVATE).edit().clear().commit()
                    requireContext().getSharedPreferences(SlotStore.SLOT_PREFS_NAME, Context.MODE_PRIVATE).edit().clear().commit()
                    
                    // 2. Delete all files in the app's internal data directory (except lib)
                    val dataDir = requireContext().filesDir.parentFile
                    dataDir?.listFiles()?.forEach { file ->
                        if (file.name != "lib") {
                            file.deleteRecursively()
                        }
                    }

                    // 3. Force a clean restart
                    val intent = requireContext().packageManager.getLaunchIntentForPackage(requireContext().packageName)
                    intent?.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_CLEAR_TASK)
                    startActivity(intent)
                    
                    // Kill the process to ensure all static state is cleared
                    android.os.Process.killProcess(android.os.Process.myPid())
                    java.lang.System.exit(0)
                }
                .setNegativeButton("Cancel", null)
                .show()
            true
        }
            findPreference<Preference>("view_gpl_license")?.setOnPreferenceClickListener {
                startActivity(
                    NoticeAssetActivity.createIntent(
                        requireContext(),
                        getString(R.string.about_gpl_license_title),
                        "COPYING",
                        "text/plain",
                        getString(R.string.about_gpl_license_intro)
                    )
                )
                true
            }

            findPreference<Preference>("view_android_source")?.setOnPreferenceClickListener {
                openUrl(getString(R.string.android_source_repository_url))
                true
            }

            findPreference<Preference>("view_repo_notices")?.setOnPreferenceClickListener {
                startActivity(Intent(requireContext(), RepoNoticeIndexActivity::class.java))
                true
            }

            findPreference<Preference>("view_android_library_licenses")?.setOnPreferenceClickListener {
                OssLicensesMenuActivity.setActivityTitle(getString(R.string.about_android_library_licenses_title))
                startActivity(Intent(requireContext(), OssLicensesMenuActivity::class.java))
                true
            }

            findPreference<Preference>("view_third_party_inventory")?.setOnPreferenceClickListener {
                startActivity(
                    NoticeAssetActivity.createIntent(
                        requireContext(),
                        getString(R.string.about_spdx_inventory_title),
                        "THIRD-PARTY.spdx.json",
                        "application/json"
                    )
                )
                true
            }



        findPreference<Preference>("visit_gitlab")?.setOnPreferenceClickListener {
                openUrl("https://gitlab.com/rpncalculators/c43")
            true

        }



        findPreference<Preference>("view_wiki")?.setOnPreferenceClickListener {
                openUrl("https://gitlab.com/rpncalculators/c43/-/wikis/home")
            true

        }



        findPreference<Preference>("visit_swissmicros")?.setOnPreferenceClickListener {
                openUrl("https://www.swissmicros.com")
            true

        }



        findPreference<Preference>("view_manual")?.setOnPreferenceClickListener {

            pdfLauncher.launch("application/pdf")

            true

        }

    }

    private fun refreshBundledProgramsPreference() {
        val pref = findPreference<Preference>("install_bundled_programs") ?: return
        val context = requireContext()
        val meta = BundledProgramsManager.readBundleMetadata(context)
        val workDirUri = WorkDirectory.readTreeUriString(context)
        val installedVersion = BundledProgramsManager.readInstalledVersion(context)
        val installedTreeUri = BundledProgramsManager.readInstalledTreeUri(context)
        val status = BundledProgramsManager.resolveStatus(meta, workDirUri, installedVersion, installedTreeUri)
        pref.summary = BundledProgramsManager.formatPreferenceSummary(status, meta, installedVersion)
        pref.isEnabled = status != BundledProgramsManager.BundleStatus.UNAVAILABLE &&
            status != BundledProgramsManager.BundleStatus.WORK_DIR_NOT_SET
    }

    private fun handleInstallBundledProgramsClick() {
        val context = requireContext()
        val workDirUri = WorkDirectory.readTreeUriString(context)
        val meta = BundledProgramsManager.readBundleMetadata(context)
        if (workDirUri.isNullOrEmpty() || meta == null) {
            refreshBundledProgramsPreference()
            return
        }
        val installedVersion = BundledProgramsManager.readInstalledVersion(context)
        val installedTreeUri = BundledProgramsManager.readInstalledTreeUri(context)
        val status = BundledProgramsManager.resolveStatus(meta, workDirUri, installedVersion, installedTreeUri)
        val actionLabel = when (status) {
            BundledProgramsManager.BundleStatus.UPDATE_AVAILABLE -> "Update"
            BundledProgramsManager.BundleStatus.UP_TO_DATE -> "Reinstall"
            else -> "Install"
        }

        MaterialAlertDialogBuilder(context)
            .setTitle("$actionLabel Bundled Programs (${meta.version})")
            .setMessage(
                "Extract ${meta.programCount} SwissMicros programs (.p47, .p47u, .txt) into PROGRAMS/ (including PROGRAMS/ALMA47/ and PROGRAMS/tvm/) " +
                    "and ${meta.dataCount} data tables (.d47) into DATA/?\n\n" +
                    "Your own custom programs and files will NOT be removed or modified."
            )
            .setPositiveButton(actionLabel) { _, _ ->
                runBundledProgramsInstall(workDirUri, meta)
            }
            .setNegativeButton("Cancel", null)
            .show()
    }

    private fun runBundledProgramsInstall(
        workDirUri: String,
        meta: BundledProgramsManager.BundleMetadata,
    ) {
        val appContext = requireContext().applicationContext
        val dialogContext = requireContext()
        val density = resources.displayMetrics.density
        val pad = (24 * density).toInt()
        val statusView = TextView(dialogContext).apply {
            text = "Preparing extraction (0 / ${meta.fileCount})..."
            setPadding(pad, pad / 2, pad, pad / 2)
        }
        val progressDialog = MaterialAlertDialogBuilder(dialogContext)
            .setTitle("Installing Bundled Programs")
            .setView(statusView)
            .setCancelable(false)
            .create()
        activeProgressDialog = progressDialog
        progressDialog.show()

        Thread {
            val result = try {
                BundledProgramsManager.installOrUpdate(appContext, workDirUri) { progress ->
                    activity?.runOnUiThread {
                        if (isAdded && progressDialog.isShowing) {
                            statusView.text =
                                "Extracting ${progress.processedFiles} / ${progress.totalFiles}\n${progress.currentPath}"
                        }
                    }
                }
            } catch (_: Exception) {
                null
            }

            activity?.runOnUiThread {
                if (progressDialog.isShowing) {
                    progressDialog.dismiss()
                }
                if (activeProgressDialog === progressDialog) {
                    activeProgressDialog = null
                }
                if (!isAdded) {
                    return@runOnUiThread
                }
                refreshBundledProgramsPreference()
                if (result == null) {
                    MaterialAlertDialogBuilder(requireContext())
                        .setTitle("Installation Failed")
                        .setMessage("Could not access the Work Directory. Try selecting your Work Directory again.")
                        .setPositiveButton("OK", null)
                        .show()
                } else {
                    val title = if (result.failedFiles == 0) {
                        "Bundled Programs Installed"
                    } else {
                        "Installed with Warnings"
                    }
                    val details = buildString {
                        append("SwissMicros bundle ${result.version} synced to PROGRAMS/ and DATA/.\n\n")
                        append("• Created: ${result.createdFiles}\n")
                        append("• Updated: ${result.updatedFiles}\n")
                        append("• Already up to date: ${result.unchangedFiles}")
                        if (result.failedFiles > 0) {
                            append("\n• Failed: ${result.failedFiles}")
                        }
                    }
                    MaterialAlertDialogBuilder(requireContext())
                        .setTitle(title)
                        .setMessage(details)
                        .setPositiveButton("OK", null)
                        .show()
                }
            }
        }.start()
    }

}
