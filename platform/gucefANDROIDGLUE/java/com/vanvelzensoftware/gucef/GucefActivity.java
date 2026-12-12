package com.vanvelzensoftware.gucef;

import android.content.ActivityNotFoundException;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.res.AssetManager;
import android.net.Uri;
import android.os.Bundle;
import android.util.Log;
import android.view.View;

import androidx.core.view.WindowCompat;
import androidx.core.view.WindowInsetsCompat;
import androidx.core.view.WindowInsetsControllerCompat;

import com.google.androidgamesdk.GameActivity;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicReference;

/**
 * The activity of GUCEF applications. It puts the assets of the apk where the native side expects them, asks for the
 * permissions the application needs at run time, and offers the services of the system the native code calls:
 * the clipboard and the browser. The native part is libgucefANDROIDGLUE (android_main), which starts the application
 * library named by the gucef.app_lib meta-data of the manifest.
 */
public class GucefActivity extends GameActivity {

    private static final String TAG = "GucefActivity";

    /** Directory in the files directory of the app that has the extracted assets: bin/ and data/ */
    private static final String ASSET_ROOT = "gucef";
    private static final String[] ASSET_DIRS = { "bin", "data" };
    private static final int PERMISSION_REQUEST_CODE = 4711;
    private static final long CLIPBOARD_WAIT_MS = 1000;

    private String appLibrary = "";
    private String[] runtimePermissions = new String[0];

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        readMetaData();
        extractAssetsWhenChanged();
        requestMissingPermissions();
        super.onCreate(savedInstanceState);
        hideSystemBars();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            hideSystemBars();
        }
    }

    private void readMetaData() {
        try {
            Bundle data = getPackageManager().getActivityInfo(getComponentName(), PackageManager.GET_META_DATA).metaData;
            if (data != null) {
                String library = data.getString("gucef.app_lib");
                if (library != null) {
                    appLibrary = library;
                }
                String permissions = data.getString("gucef.runtime_permissions");
                if (permissions != null && !permissions.isEmpty()) {
                    runtimePermissions = permissions.split(",");
                }
            }
        } catch (PackageManager.NameNotFoundException e) {
            Log.e(TAG, "Cannot read the meta-data of the activity", e);
        }
    }

    // ---------------------------------------------------------------- assets

    /** Copies assets/bin and assets/data to files/gucef when the app is new or was updated */
    private void extractAssetsWhenChanged() {
        try {
            PackageInfo packageInfo = getPackageManager().getPackageInfo(getPackageName(), 0);
            String stamp = packageInfo.getLongVersionCode() + ":" + packageInfo.lastUpdateTime;
            SharedPreferences preferences = getSharedPreferences("gucef", MODE_PRIVATE);
            File root = new File(getFilesDir(), ASSET_ROOT);
            if (stamp.equals(preferences.getString("assetsStamp", "")) && root.isDirectory()) {
                return;
            }

            deleteRecursively(root);
            AssetManager assets = getAssets();
            for (String dir : ASSET_DIRS) {
                copyAssets(assets, dir, new File(root, dir));
            }
            preferences.edit().putString("assetsStamp", stamp).apply();
        } catch (PackageManager.NameNotFoundException | IOException e) {
            Log.e(TAG, "Cannot extract the assets", e);
        }
    }

    private void copyAssets(AssetManager assets, String assetPath, File target) throws IOException {
        String[] children = assets.list(assetPath);
        if (children != null && children.length > 0) {
            if (!target.isDirectory() && !target.mkdirs()) {
                throw new IOException("Cannot create " + target);
            }
            for (String child : children) {
                copyAssets(assets, assetPath + "/" + child, new File(target, child));
            }
            return;
        }

        // a file, or a directory with nothing in it, which open() then refuses
        try (InputStream in = assets.open(assetPath)) {
            File parent = target.getParentFile();
            if (parent != null && !parent.isDirectory() && !parent.mkdirs()) {
                throw new IOException("Cannot create " + parent);
            }
            try (OutputStream out = new FileOutputStream(target)) {
                byte[] buffer = new byte[64 * 1024];
                int read;
                while ((read = in.read(buffer)) > 0) {
                    out.write(buffer, 0, read);
                }
            }
        } catch (java.io.FileNotFoundException e) {
            if (!target.isDirectory()) {
                target.mkdirs();
            }
        }
    }

    private static void deleteRecursively(File file) {
        File[] children = file.listFiles();
        if (children != null) {
            for (File child : children) {
                deleteRecursively(child);
            }
        }
        file.delete();
    }

    // ----------------------------------------------------------- permissions

    private void requestMissingPermissions() {
        List<String> missing = new ArrayList<>();
        for (String permission : runtimePermissions) {
            String name = permission.trim();
            if (!name.isEmpty() && checkSelfPermission(name) != PackageManager.PERMISSION_GRANTED) {
                missing.add(name);
            }
        }
        if (!missing.isEmpty()) {
            requestPermissions(missing.toArray(new String[0]), PERMISSION_REQUEST_CODE);
        }
    }

    // --------------------------------------------------------------- display

    private void hideSystemBars() {
        WindowCompat.setDecorFitsSystemWindows(getWindow(), false);
        View decorView = getWindow().getDecorView();
        WindowInsetsControllerCompat controller = WindowCompat.getInsetsController(getWindow(), decorView);
        if (controller != null) {
            controller.setSystemBarsBehavior(WindowInsetsControllerCompat.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            controller.hide(WindowInsetsCompat.Type.systemBars());
        }
    }

    // --------------------------------------------- called from the native side

    /** The name of the application library without the lib prefix and the .so suffix */
    public String getGucefAppLibrary() {
        return appLibrary;
    }

    /** Arguments for GUCEF_OSMain, from the gucef.args extra of the intent that started the activity (for testing) */
    public String[] getGucefArguments() {
        String[] arguments = getIntent() != null ? getIntent().getStringArrayExtra("gucef.args") : null;
        return arguments != null ? arguments : new String[0];
    }

    public String getCacheDirPath() {
        return getCacheDir().getAbsolutePath();
    }

    public boolean setClipboardText(final String text) {
        final AtomicReference<Boolean> result = new AtomicReference<>(Boolean.FALSE);
        final CountDownLatch done = new CountDownLatch(1);
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    ClipboardManager clipboard = (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
                    clipboard.setPrimaryClip(ClipData.newPlainText("text", text));
                    result.set(Boolean.TRUE);
                } catch (RuntimeException e) {
                    Log.e(TAG, "Cannot set the clipboard", e);
                } finally {
                    done.countDown();
                }
            }
        });
        return awaitResult(done) && result.get();
    }

    public String getClipboardText() {
        final AtomicReference<String> result = new AtomicReference<>("");
        final CountDownLatch done = new CountDownLatch(1);
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                try {
                    ClipboardManager clipboard = (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
                    ClipData clip = clipboard.getPrimaryClip();
                    if (clip != null && clip.getItemCount() > 0) {
                        CharSequence text = clip.getItemAt(0).coerceToText(GucefActivity.this);
                        if (text != null) {
                            result.set(text.toString());
                        }
                    }
                } catch (RuntimeException e) {
                    Log.e(TAG, "Cannot read the clipboard", e);
                } finally {
                    done.countDown();
                }
            }
        });
        awaitResult(done);
        return result.get();
    }

    private static boolean awaitResult(CountDownLatch done) {
        try {
            return done.await(CLIPBOARD_WAIT_MS, TimeUnit.MILLISECONDS);
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
            return false;
        }
    }

    public boolean openUrl(String url) {
        try {
            Intent intent = new Intent(Intent.ACTION_VIEW, Uri.parse(url));
            intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            startActivity(intent);
            return true;
        } catch (ActivityNotFoundException e) {
            return false;
        }
    }
}
