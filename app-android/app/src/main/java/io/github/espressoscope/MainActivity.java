package io.github.espressoscope;

import android.app.Activity;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.net.Uri;
import android.os.Bundle;
import android.util.Log;
import android.view.GestureDetector;
import android.view.MotionEvent;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.EditText;
import android.widget.SeekBar;
import android.widget.TextView;
import android.widget.Toast;

import com.github.chrisbanes.photoview.PhotoView;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

import androidx.core.content.FileProvider;

public class MainActivity extends Activity
        implements MjpegStream.Listener, WifiBinder.Listener {

    private static final String TAG = "MainActivity";
    private static final String PREFS = "myPreferences";

    /** Auflösungen der OV2640, Index = Wert für "framesize" in der Firmware. */
    private static final String[] RESOLUTIONS = {
            "96×96", "QQVGA 160×120", "QCIF 176×144", "HQVGA 240×176", "240×240",
            "QVGA 320×240", "CIF 400×296", "HVGA 480×320", "VGA 640×480",
            "SVGA 800×600", "XGA 1024×768", "HD 1280×720", "SXGA 1280×1024",
            "UXGA 1600×1200"
    };

    private final ExecutorService commandExecutor = Executors.newSingleThreadExecutor();
    private final ExecutorService fileExecutor = Executors.newSingleThreadExecutor();

    private PhotoView photoView;
    private EditText ipText;
    private TextView statusText;
    private Button connectButton;
    private Button recordButton;

    private MjpegStream stream;
    private WifiBinder wifiBinder;

    /** Soll gestreamt werden (vom Nutzer eingeschaltet)? */
    private boolean wantStream = false;
    private volatile boolean isRecording = false;
    private volatile byte[] latestJpeg;
    private volatile File lastSavedFile;
    private int recordedFrames = 0;
    private boolean isTimelapse = false;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);

        stream = new MjpegStream(this);
        wifiBinder = new WifiBinder(this, this);
        wifiBinder.start();

        photoView = findViewById(R.id.monitor);
        ipText = findViewById(R.id.ip);
        statusText = findViewById(R.id.status);
        connectButton = findViewById(R.id.connect);
        recordButton = findViewById(R.id.recordButton);

        ipText.setText(loadIpAddress());

        setupImageView();
        setupButtons();
        setupSliders();
        setStatus(getString(R.string.status_idle), false);
    }

    // ------------------------------------------------------------------ Lebenszyklus

    @Override
    protected void onStart() {
        super.onStart();
        if (wantStream) stream.start(getHost());
    }

    @Override
    protected void onStop() {
        super.onStop();
        // Im Hintergrund nicht weiter streamen (spart Akku, gibt den Stream frei).
        stream.stop();
        if (isRecording) stopRecording();
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        stream.stop();
        wifiBinder.stop();
        commandExecutor.shutdownNow();
        fileExecutor.shutdown();
    }

    // ------------------------------------------------------------------ Aufbau UI

    private void setupImageView() {
        photoView.setMaximumScale(6);
        photoView.setMediumScale(3);
        photoView.setOnDoubleTapListener(new GestureDetector.OnDoubleTapListener() {
            @Override
            public boolean onSingleTapConfirmed(MotionEvent e) {
                return false;
            }

            @Override
            public boolean onDoubleTap(MotionEvent e) {
                photoView.setScale(1f, true);
                return true;
            }

            @Override
            public boolean onDoubleTapEvent(MotionEvent e) {
                return false;
            }
        });
    }

    private void setupButtons() {
        connectButton.setOnClickListener(v -> {
            if (wantStream) {
                wantStream = false;
                stream.stop();
                connectButton.setText(R.string.connect);
            } else {
                String host = getHost();
                if (host.isEmpty()) {
                    toast(getString(R.string.err_no_ip));
                    return;
                }
                saveIpAddress(host);
                wantStream = true;
                if (!wifiBinder.isBound()) {
                    toast(getString(R.string.hint_wifi));
                }
                stream.start(host);
                connectButton.setText(R.string.disconnect);
            }
        });

        findViewById(R.id.snapButton).setOnClickListener(v -> snapImage());

        recordButton.setOnClickListener(v -> {
            if (isRecording) stopRecording();
            else startRecording();
        });

        findViewById(R.id.btnOpenGallery).setOnClickListener(v ->
                startActivity(new Intent(this, GalleryActivity.class)));

        findViewById(R.id.statusButton).setOnClickListener(v -> {
            Intent intent = new Intent(this, StatusActivity.class);
            intent.putExtra("IP", getHost());
            startActivity(intent);
        });

        findViewById(R.id.btnShare).setOnClickListener(v -> shareLastImage());

        Button timelapseSwitch = findViewById(R.id.timelapseSwitch);
        timelapseSwitch.setOnClickListener(v -> {
            isTimelapse = !isTimelapse;
            sendControl("isTimelapse", isTimelapse ? 1 : 0);
            timelapseSwitch.setText(isTimelapse ? R.string.stop : R.string.start);
            timelapseSwitch.setBackgroundColor(isTimelapse ? Color.rgb(200, 60, 60) : Color.rgb(60, 150, 80));
        });
    }

    private void setupSliders() {
        SeekBar lampSlider = findViewById(R.id.lampSlider);
        TextView lampValue = findViewById(R.id.lampValue);
        lampValue.setText(getString(R.string.lamp_value, 0));
        lampSlider.setOnSeekBarChangeListener(new SimpleSeek() {
            @Override
            public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
                lampValue.setText(getString(R.string.lamp_value, p));
                if (fromUser) sendControlThrottled("lamp", p);
            }

            @Override
            public void onStopTrackingTouch(SeekBar s) {
                sendControl("lamp", s.getProgress());
            }
        });

        // Fokus: Schieber zeigt die Schrittzahl, beim Loslassen wird bewegt und
        // der Schieber springt zurück in die Mitte (wie in der Weboberfläche).
        SeekBar focusSlider = findViewById(R.id.focusSlider);
        TextView focusValue = findViewById(R.id.focusValue);
        focusValue.setText(getString(R.string.focus_value, 0));
        focusSlider.setOnSeekBarChangeListener(new SimpleSeek() {
            @Override
            public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
                focusValue.setText(getString(R.string.focus_value, focusSteps(p)));
            }

            @Override
            public void onStopTrackingTouch(SeekBar s) {
                int steps = focusSteps(s.getProgress());
                if (steps != 0) sendControl("focusSlider", steps);
                s.setProgress(s.getMax() / 2);
            }
        });

        SeekBar resolutionSlider = findViewById(R.id.resolutionSlider);
        TextView resolutionValue = findViewById(R.id.resolutionValue);
        resolutionValue.setText(getString(R.string.resolution_value, RESOLUTIONS[resolutionSlider.getProgress()]));
        resolutionSlider.setOnSeekBarChangeListener(new SimpleSeek() {
            @Override
            public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
                resolutionValue.setText(getString(R.string.resolution_value, RESOLUTIONS[p]));
            }

            @Override
            public void onStopTrackingTouch(SeekBar s) {
                sendControl("framesize", s.getProgress());
            }
        });

        // Belichtungskorrektur -2 … +2 (SeekBar 0 … 4)
        SeekBar aeSlider = findViewById(R.id.aecSlider);
        TextView aeValue = findViewById(R.id.aecValue);
        aeValue.setText(getString(R.string.ae_value, aeSlider.getProgress() - 2));
        aeSlider.setOnSeekBarChangeListener(new SimpleSeek() {
            @Override
            public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
                aeValue.setText(getString(R.string.ae_value, p - 2));
                if (fromUser) sendControl("ae_level", p - 2);
            }
        });

        SeekBar timelapseSlider = findViewById(R.id.timelapseSlider);
        TextView timelapseValue = findViewById(R.id.timelapseValue);
        timelapseValue.setText(getString(R.string.timelapse_value, 0));
        timelapseSlider.setOnSeekBarChangeListener(new SimpleSeek() {
            @Override
            public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
                timelapseValue.setText(getString(R.string.timelapse_value, p));
            }

            @Override
            public void onStopTrackingTouch(SeekBar s) {
                sendControl("timelapseInterval", s.getProgress());
            }
        });
    }

    /** SeekBar 0…200 → Fokusschritte -500…+500 in 50er-Schritten. */
    private static int focusSteps(int progress) {
        int raw = (progress - 100) * 5;
        return Math.round(raw / 50f) * 50;
    }

    // ------------------------------------------------------------------ Stream-Callbacks

    @Override
    public void onFrame(byte[] jpeg, Bitmap bitmap) {
        latestJpeg = jpeg;
        if (isRecording) saveJpeg(jpeg, false);
        runOnUiThread(() -> photoView.setImageBitmap(bitmap));
    }

    @Override
    public void onStatus(String text, boolean connected) {
        runOnUiThread(() -> setStatus(text, connected));
    }

    @Override
    public void onWifiChanged(boolean bound) {
        Log.i(TAG, "WLAN gebunden: " + bound);
        if (!bound && wantStream) {
            runOnUiThread(() -> setStatus(getString(R.string.status_wifi_lost), false));
        }
    }

    private void setStatus(String text, boolean connected) {
        statusText.setText(text);
        statusText.setTextColor(connected ? Color.rgb(40, 150, 60) : Color.GRAY);
    }

    // ------------------------------------------------------------------ Steuerbefehle

    private long lastThrottled = 0;

    private void sendControlThrottled(String var, int value) {
        long now = System.currentTimeMillis();
        if (now - lastThrottled < 150) return;
        lastThrottled = now;
        sendControl(var, value);
    }

    private void sendControl(String var, int value) {
        String url = "http://" + getHost() + "/control?var=" + var + "&val=" + value;
        commandExecutor.execute(() -> {
            HttpURLConnection c = null;
            try {
                c = (HttpURLConnection) new URL(url).openConnection();
                c.setConnectTimeout(3000);
                c.setReadTimeout(3000);
                int code = c.getResponseCode();
                InputStream in = c.getInputStream();
                while (in.read() != -1) { /* Antwort verwerfen */ }
                in.close();
                if (code != 200) Log.w(TAG, url + " -> HTTP " + code);
            } catch (IOException e) {
                Log.w(TAG, "Befehl fehlgeschlagen: " + url + " " + e);
                toast(getString(R.string.err_command, var));
            } finally {
                if (c != null) c.disconnect();
            }
        });
    }

    // ------------------------------------------------------------------ Fotos & Aufnahme

    private void snapImage() {
        byte[] jpeg = latestJpeg;
        if (jpeg == null) {
            toast(getString(R.string.err_no_stream));
            return;
        }
        saveJpeg(jpeg, true);
    }

    private void startRecording() {
        if (latestJpeg == null) {
            toast(getString(R.string.err_no_stream));
            return;
        }
        recordedFrames = 0;
        isRecording = true;
        recordButton.setText(R.string.record_stop);
    }

    private void stopRecording() {
        isRecording = false;
        recordButton.setText(R.string.record_start);
        toast(getString(R.string.record_done, recordedFrames));
    }

    /** Speichert das Original-JPEG (ohne Neukomprimierung) im App-Speicher. */
    private void saveJpeg(byte[] jpeg, boolean announce) {
        fileExecutor.execute(() -> {
            String ts = new SimpleDateFormat("yyyyMMdd_HHmmss_SSS", Locale.US).format(new Date());
            File file = new File(getFilesDir(), "IMG_" + ts + ".jpg");
            try (FileOutputStream fos = new FileOutputStream(file)) {
                fos.write(jpeg);
                lastSavedFile = file;
                if (isRecording) recordedFrames++;
                if (announce) toast(getString(R.string.saved, file.getName()));
            } catch (IOException e) {
                Log.e(TAG, "Speichern fehlgeschlagen", e);
                toast(getString(R.string.err_save));
            }
        });
    }

    private void shareLastImage() {
        File f = lastSavedFile;
        if (f == null || !f.exists()) {
            toast(getString(R.string.err_no_photo));
            return;
        }
        Uri uri = FileProvider.getUriForFile(this, getPackageName() + ".fileprovider", f);
        Intent send = new Intent(Intent.ACTION_SEND);
        send.setType("image/jpeg");
        send.putExtra(Intent.EXTRA_STREAM, uri);
        send.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
        startActivity(Intent.createChooser(send, getString(R.string.share)));
    }

    // ------------------------------------------------------------------ Hilfsfunktionen

    private String getHost() {
        String h = ipText.getText().toString().trim();
        if (h.startsWith("http://")) h = h.substring(7);
        while (h.endsWith("/")) h = h.substring(0, h.length() - 1);
        return h;
    }

    private void saveIpAddress(String ip) {
        SharedPreferences p = getSharedPreferences(PREFS, MODE_PRIVATE);
        p.edit().putString("ipAddress", ip).apply();
    }

    private String loadIpAddress() {
        return getSharedPreferences(PREFS, MODE_PRIVATE).getString("ipAddress", "192.168.4.1");
    }

    private void toast(String msg) {
        runOnUiThread(() -> Toast.makeText(MainActivity.this, msg, Toast.LENGTH_SHORT).show());
    }

    private abstract static class SimpleSeek implements SeekBar.OnSeekBarChangeListener {
        @Override
        public void onProgressChanged(SeekBar s, int p, boolean fromUser) {
        }

        @Override
        public void onStartTrackingTouch(SeekBar s) {
        }

        @Override
        public void onStopTrackingTouch(SeekBar s) {
        }
    }
}
