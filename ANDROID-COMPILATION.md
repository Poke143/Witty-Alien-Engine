# Android ARM64/OEX compilation

The repository includes `.github/workflows/android-oex.yml`.

1. Upload the complete contents of this project to `Poke143/Witty-Alien-Engine` (keep the `.github/workflows` folder).
2. In GitHub, open **Actions** and select **Build Witty Alien Android OEX**.
3. Press **Run workflow**.
4. Wait for the run to finish. If successful, download the `Witty-Alien-OEX-ARM64` artifact from the run's **Artifacts** section.

The workflow uses Android NDK 27.2.12479018 to compile the C++ UCI engine for `arm64-v8a`, places the resulting executable in the OEX app's `jniLibs` folder, and runs the Gradle debug APK build.

A successful workflow is still only a build result. The APK must be installed and its engine discovered/launched in Chessis to verify full OEX compatibility. If the workflow fails, open the failed step's log; do not treat an unbuilt APK as ready.
