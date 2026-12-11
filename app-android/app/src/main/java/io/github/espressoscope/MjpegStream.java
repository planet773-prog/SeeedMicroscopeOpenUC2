package io.github.espressoscope;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.util.Log;

import java.io.BufferedInputStream;
import java.io.ByteArrayOutputStream;
import java.io.EOFException;
import java.io.IOException;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.Locale;

/**
 * Liest den MJPEG-Stream des Mikroskops (http://IP:81/) in einem eigenen Thread.
 *
 * Gegenüber der Originalversion:
 * - liest Kopfzeilen und Bilddaten aus EINEM Datenstrom (vorher gingen durch
 *   einen zweiten Puffer Bytes verloren, das Bild riss ab),
 * - decodiert direkt im Speicher statt jedes Bild auf den Speicher zu schreiben,
 * - verbindet sich nach Abbrüchen automatisch neu (mit wachsender Wartezeit).
 */
public class MjpegStream {

    public interface Listener {
        /** Neues Bild. jpeg = Originaldaten vom Mikroskop, bitmap = decodiert. */
        void onFrame(byte[] jpeg, Bitmap bitmap);

        /** Statusmeldung für die Anzeige. */
        void onStatus(String text, boolean connected);
    }

    private static final String TAG = "MjpegStream";
    private static final int CONNECT_TIMEOUT_MS = 6000;
    private static final int READ_TIMEOUT_MS = 10000;
    private static final int MAX_FRAME_BYTES = 4 * 1024 * 1024;

    private final Listener listener;
    private volatile boolean running = false;
    private volatile String host;
    private Thread thread;
    private volatile HttpURLConnection connection;

    public MjpegStream(Listener listener) {
        this.listener = listener;
    }

    public boolean isRunning() {
        return running;
    }

    public synchronized void start(String host) {
        stop();
        this.host = host.trim();
        running = true;
        thread = new Thread(this::loop, "mjpeg-stream");
        thread.start();
    }

    public synchronized void stop() {
        running = false;
        HttpURLConnection c = connection;
        if (c != null) c.disconnect();
        if (thread != null) thread.interrupt();
        thread = null;
    }

    private void loop() {
        int attempt = 0;
        while (running) {
            String url = "http://" + host + ":81/";
            listener.onStatus(attempt == 0
                    ? "Verbinde mit " + host + " …"
                    : "Neuer Verbindungsversuch (" + attempt + ") …", false);
            try {
                readStream(url);
                attempt = 0; // Stream lief und wurde normal beendet
            } catch (IOException e) {
                Log.w(TAG, "Stream-Fehler: " + e);
                if (!running) break;
                attempt++;
                listener.onStatus(describe(e), false);
            }
            if (!running) break;
            // Wartezeit: 1 s, 2 s, 4 s … höchstens 8 s
            long wait = Math.min(8000, 1000L << Math.min(attempt, 3));
            try {
                Thread.sleep(wait);
            } catch (InterruptedException ie) {
                break;
            }
        }
        listener.onStatus("Getrennt", false);
    }

    private void readStream(String url) throws IOException {
        HttpURLConnection c = (HttpURLConnection) new URL(url).openConnection();
        connection = c;
        try {
            c.setConnectTimeout(CONNECT_TIMEOUT_MS);
            c.setReadTimeout(READ_TIMEOUT_MS);
            c.setUseCaches(false);
            c.connect();
            int code = c.getResponseCode();
            if (code != 200) {
                throw new IOException("HTTP " + code);
            }
            InputStream in = new BufferedInputStream(c.getInputStream(), 64 * 1024);
            boolean first = true;
            while (running) {
                int len = readPartHeader(in);
                byte[] jpeg = (len > 0) ? readExactly(in, len) : readJpegByMarkers(in);
                Bitmap bmp = BitmapFactory.decodeByteArray(jpeg, 0, jpeg.length);
                if (bmp == null) continue; // kaputtes Bild überspringen
                if (first) {
                    listener.onStatus("Verbunden mit " + host, true);
                    first = false;
                }
                listener.onFrame(jpeg, bmp);
            }
        } finally {
            c.disconnect();
            connection = null;
        }
    }

    /** Liest die Kopfzeilen eines Teils. Liefert Content-Length oder -1. */
    private int readPartHeader(InputStream in) throws IOException {
        int length = -1;
        boolean sawHeader = false;
        for (int i = 0; i < 64; i++) {
            String line = readLine(in);
            if (line.isEmpty()) {
                if (sawHeader) return length; // Leerzeile nach den Kopfzeilen
                continue;                     // Leerzeilen vor der Grenze
            }
            sawHeader = true;
            String lower = line.toLowerCase(Locale.ROOT);
            if (lower.startsWith("content-length:")) {
                try {
                    length = Integer.parseInt(line.substring(15).trim());
                } catch (NumberFormatException ignored) {
                    length = -1;
                }
            }
        }
        throw new IOException("Ungültige Stream-Daten");
    }

    private static String readLine(InputStream in) throws IOException {
        StringBuilder sb = new StringBuilder();
        int b;
        while ((b = in.read()) != -1) {
            if (b == '\n') break;
            if (b != '\r') sb.append((char) b);
            if (sb.length() > 512) break;
        }
        if (b == -1 && sb.length() == 0) throw new EOFException("Stream beendet");
        return sb.toString();
    }

    private static byte[] readExactly(InputStream in, int len) throws IOException {
        if (len > MAX_FRAME_BYTES) throw new IOException("Bild zu gross: " + len);
        byte[] buf = new byte[len];
        int off = 0;
        while (off < len) {
            int n = in.read(buf, off, len - off);
            if (n < 0) throw new EOFException("Stream beendet");
            off += n;
        }
        return buf;
    }

    /** Ersatz, falls kein Content-Length kommt: JPEG von FFD8 bis FFD9 lesen. */
    private static byte[] readJpegByMarkers(InputStream in) throws IOException {
        int prev = -1, b;
        while (true) { // Anfang suchen
            b = in.read();
            if (b < 0) throw new EOFException("Stream beendet");
            if (prev == 0xFF && b == 0xD8) break;
            prev = b;
        }
        ByteArrayOutputStream out = new ByteArrayOutputStream(64 * 1024);
        out.write(0xFF);
        out.write(0xD8);
        prev = -1;
        while (true) {
            b = in.read();
            if (b < 0) throw new EOFException("Stream beendet");
            out.write(b);
            if (prev == 0xFF && b == 0xD9) break;
            if (out.size() > MAX_FRAME_BYTES) throw new IOException("Bild zu gross");
            prev = b;
        }
        return out.toByteArray();
    }

    private static String describe(IOException e) {
        String m = String.valueOf(e.getMessage());
        if (e instanceof java.net.SocketTimeoutException) {
            return "Zeitüberschreitung – Mikroskop antwortet nicht";
        }
        if (e instanceof java.net.ConnectException || m.contains("ECONNREFUSED")
                || m.contains("EHOSTUNREACH") || m.contains("ENETUNREACH")) {
            return "Mikroskop nicht erreichbar – mit dessen WLAN verbunden?";
        }
        if (e instanceof EOFException) {
            return "Verbindung unterbrochen";
        }
        return "Verbindungsfehler: " + m;
    }
}
