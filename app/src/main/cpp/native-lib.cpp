#include <jni.h>
#include <string>
#include <android/bitmap.h>
#include "opencv2/imgproc.hpp"
#include "opencv2/imgcodecs.hpp"
#include "opencv2/core.hpp"

using namespace cv;

static Mat bitmapToMat(JNIEnv *env, jobject bitmap) {
    AndroidBitmapInfo info;
    void* pixels = nullptr;
    AndroidBitmap_getInfo(env, bitmap, &info);
    AndroidBitmap_lockPixels(env, bitmap, &pixels);
    Mat mat(info.height, info.width, CV_8UC4, pixels);
    Mat bgr;
    cvtColor(mat, bgr, COLOR_RGBA2BGR);
    AndroidBitmap_unlockPixels(env, bitmap);
    return bgr.clone();
}

static jobject matToBitmap(JNIEnv *env, const Mat &src) {
    int width = src.cols;
    int height = src.rows;
    jclass bitmapCls = env->FindClass("android/graphics/Bitmap");
    jmethodID createBitmap = env->GetStaticMethodID(bitmapCls, "createBitmap",
                                                    "(IILandroid/graphics/Bitmap$Config;)Landroid/graphics/Bitmap;");
    jclass bmpCfg = env->FindClass("android/graphics/Bitmap$Config");
    jmethodID valueOf = env->GetStaticMethodID(bmpCfg, "valueOf",
                                               "(Ljava/lang/String;)Landroid/graphics/Bitmap$Config;");
    jstring arg = env->NewStringUTF("ARGB_8888");
    jobject config = env->CallStaticObjectMethod(bmpCfg, valueOf, arg);
    jobject bitmap = env->CallStaticObjectMethod(bitmapCls, createBitmap, width, height, config);

    AndroidBitmapInfo info;
    void* pixels = nullptr;
    AndroidBitmap_getInfo(env, bitmap, &info);
    AndroidBitmap_lockPixels(env, bitmap, &pixels);

    Mat dst(height, width, CV_8UC4, pixels);
    Mat tmp;
    cvtColor(src, tmp, COLOR_BGR2RGBA);
    tmp.copyTo(dst);

    AndroidBitmap_unlockPixels(env, bitmap);
    return bitmap;
}

static Mat apply_canny(const Mat &frame) {
    Mat gray, edges, edgesColor;
    cvtColor(frame, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, gray, Size(5,5), 1.5);
    Canny(gray, edges, 50, 150);
    cvtColor(edges, edgesColor, COLOR_GRAY2BGR);
    return edgesColor;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_example_flam_NativeLib_processFrame(JNIEnv* env, jobject /* this */, jobject bitmap) {
    Mat src = bitmapToMat(env, bitmap);
    Mat out = apply_canny(src);
    return matToBitmap(env, out);
}
