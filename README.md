# FlamAssignment - Option B (Full Version with extras)

## What's included
- Android (Kotlin) camera preview using TextureView
- Native JNI bridge and OpenCV C++ processing (Canny edge detection)
- OpenGL ES 2.0 renderer (TextureRenderer + Shader with effect modes)
- TypeScript web viewer (static sample + simulated stream + simple effects)
- CMake lists and Gradle placeholders to integrate NDK/OpenCV
- Sample processed image: web/sample_frame.png

## How to build (high level)
1. Install Android Studio + NDK + CMake.
2. Download OpenCV Android SDK and copy `sdk/native/jni/include` and `sdk/native/libs` into the project (or install as dependency).
3. Open the `app` module in Android Studio. Make sure `externalNativeBuild` points to `src/main/cpp/CMakeLists.txt`.
4. Build and run on a device (camera access required).
5. For web viewer:
   - `cd web`
   - `npm install`
   - `npm run build`
   - Open `index.html` in the browser.

## Architecture
Camera (TextureView) -> Bitmap -> JNI (NativeLib) -> C++ OpenCV processing -> return Bitmap -> GLView upload -> OpenGL rendering.
Web viewer is a simple TypeScript static viewer to demonstrate processed frame visualization.

## Notes
- The provided files are a functional skeleton; you may need to adapt imports and Android manifest, permissions, and layout files for a full run.
- Add proper Git commits describing each implemented piece to match evaluation criteria.
