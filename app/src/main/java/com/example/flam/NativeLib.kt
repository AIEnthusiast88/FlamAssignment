package com.example.flam

import android.graphics.Bitmap

class NativeLib {
    external fun processFrame(input: Bitmap): Bitmap

    companion object {
        init {
            System.loadLibrary("opencv_processing")
        }
    }
}
