package com.example.flam

import android.content.Context
import android.graphics.Bitmap
import android.opengl.GLSurfaceView

class GLView(context: Context) : GLSurfaceView(context) {

    private val renderer = TextureRenderer()

    init {
        setEGLContextClientVersion(2)
        setRenderer(renderer)
        renderMode = RENDERMODE_WHEN_DIRTY
    }

    fun updateBitmap(bitmap: Bitmap) {
        renderer.updateBitmap(bitmap)
        requestRender()
    }
}
