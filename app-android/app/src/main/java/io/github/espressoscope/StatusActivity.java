package io.github.espressoscope;

import android.os.Bundle;
import android.widget.TableLayout;
import android.widget.TableRow;
import android.widget.TextView;
import android.widget.Toast;

import com.android.volley.DefaultRetryPolicy;
import com.android.volley.Request;
import com.android.volley.RequestQueue;
import com.android.volley.toolbox.JsonObjectRequest;
import com.android.volley.toolbox.Volley;

import org.json.JSONException;
import org.json.JSONObject;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashMap;
import java.util.Iterator;
import java.util.Map;

import androidx.appcompat.app.AppCompatActivity;

public class StatusActivity extends AppCompatActivity {

    /** Deutsche Bezeichnungen für die wichtigsten Felder aus /status. */
    private static final Map<String, String> LABELS = new HashMap<>();
    static {
        LABELS.put("cam_name", "Name");
        LABELS.put("code_ver", "Firmware");
        LABELS.put("framesize", "Auflösung (Index)");
        LABELS.put("quality", "Qualität");
        LABELS.put("brightness", "Helligkeit");
        LABELS.put("contrast", "Kontrast");
        LABELS.put("saturation", "Sättigung");
        LABELS.put("lamp", "Licht");
        LABELS.put("awb", "Autom. Weissabgleich");
        LABELS.put("aec", "Autom. Belichtung");
        LABELS.put("ae_level", "Belichtungskorrektur");
        LABELS.put("aec_value", "Belichtungszeit");
        LABELS.put("agc", "Autom. Verstärkung");
        LABELS.put("hmirror", "Horizontal gespiegelt");
        LABELS.put("vflip", "Vertikal gespiegelt");
        LABELS.put("xclk", "Kameratakt (MHz)");
        LABELS.put("stream_url", "Stream-Adresse");
        LABELS.put("sd_card", "SD-Karte");
        LABELS.put("images_served", "Ausgelieferte Bilder");
        LABELS.put("timelapseInterval", "Zeitraffer-Intervall (s)");
        LABELS.put("isTimelapse", "Zeitraffer aktiv");
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_status);
        setTitle(R.string.title_status);

        String ip = getIntent().getStringExtra("IP");
        if (ip == null || ip.isEmpty()) ip = "192.168.4.1";

        RequestQueue queue = Volley.newRequestQueue(this);
        JsonObjectRequest req = new JsonObjectRequest(Request.Method.GET,
                "http://" + ip + "/status", (JSONObject) null,
                response -> {
                    try {
                        displayData(response);
                    } catch (JSONException e) {
                        Toast.makeText(this, R.string.err_status_parse, Toast.LENGTH_LONG).show();
                    }
                },
                error -> Toast.makeText(this, R.string.err_status, Toast.LENGTH_LONG).show());
        req.setRetryPolicy(new DefaultRetryPolicy(5000, 1, 1f));
        queue.add(req);
    }

    private void displayData(JSONObject data) throws JSONException {
        TableLayout table = findViewById(R.id.tableLayout);
        ArrayList<String> keys = new ArrayList<>();
        Iterator<String> it = data.keys();
        while (it.hasNext()) keys.add(it.next());
        // Bekannte Felder zuerst, dann alphabetisch
        Collections.sort(keys, (a, b) -> {
            boolean ka = LABELS.containsKey(a), kb = LABELS.containsKey(b);
            if (ka != kb) return ka ? -1 : 1;
            return a.compareToIgnoreCase(b);
        });
        for (String key : keys) {
            TableRow row = new TableRow(this);
            TextView k = new TextView(this);
            String label = LABELS.get(key);
            k.setText(label != null ? label : key);
            k.setPadding(16, 8, 16, 8);
            TextView v = new TextView(this);
            v.setText(data.get(key).toString());
            v.setPadding(16, 8, 16, 8);
            row.addView(k);
            row.addView(v);
            table.addView(row);
        }
    }
}
