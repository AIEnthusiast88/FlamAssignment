package com.example.flam

import android.opengl.GLES20
import android.util.Log

object ShaderUtils {
    const val VERTEX_SHADER = """
        attribute vec4 a_Position;
        attribute vec2 a_TexCoord;
        varying vec2 v_TexCoord;
        void main() {
            gl_Position = a_Position;
            v_TexCoord = a_TexCoord;
        }
    """
    const val FRAGMENT_SHADER = """
        precision mediump float;
        uniform sampler2D u_Texture;
        varying vec2 v_TexCoord;
        uniform int uMode;
        void main() {
            vec4 c = texture2D(u_Texture, v_TexCoord);
            if (uMode == 1) {
                float gray = (c.r + c.g + c.b) / 3.0;
                gl_FragColor = vec4(vec3(gray), c.a);
            } else if (uMode == 2) {
                gl_FragColor = vec4(vec3(1.0) - c.rgb, c.a);
            } else {
                gl_FragColor = c;
            }
        }
    """

    fun loadShader(type: Int, shaderCode: String): Int {
        val shader = GLES20.glCreateShader(type)
        GLES20.glShaderSource(shader, shaderCode)
        GLES20.glCompileShader(shader)
        val compileStatus = IntArray(1)
        GLES20.glGetShaderiv(shader, GLES20.GL_COMPILE_STATUS, compileStatus, 0)
        if (compileStatus[0] == 0) {
            Log.e("ShaderUtils", "Error compiling shader: " + GLES20.glGetShaderInfoLog(shader))
            GLES20.glDeleteShader(shader)
            return 0
        }
        return shader
    }

    fun createProgram(vs: String, fs: String): Int {
        val vertex = loadShader(GLES20.GL_VERTEX_SHADER, vs)
        val fragment = loadShader(GLES20.GL_FRAGMENT_SHADER, fs)
        val program = GLES20.glCreateProgram()
        GLES20.glAttachShader(program, vertex)
        GLES20.glAttachShader(program, fragment)
        GLES20.glLinkProgram(program)
        return program
    }
}
