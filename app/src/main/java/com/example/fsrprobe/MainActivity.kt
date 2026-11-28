package com.example.fsrprobe

import android.app.Activity
import android.os.Bundle
import android.widget.ScrollView
import android.widget.TextView

class MainActivity : Activity() {
    private external fun nativeProbe(): String

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        System.loadLibrary("fsr3_probe")
        val report = try { nativeProbe() } catch (t: Throwable) {
            "Probe failed: ${t.javaClass.simpleName}: ${t.message}"
        }
        val text = TextView(this).apply {
            textSize = 13f
            setPadding(28, 28, 28, 28)
            text = report
        }
        setContentView(ScrollView(this).apply { addView(text) })
    }
}
