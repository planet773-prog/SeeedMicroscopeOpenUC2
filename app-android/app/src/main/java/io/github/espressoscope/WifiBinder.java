package io.github.espressoscope;

import android.content.Context;
import android.net.ConnectivityManager;
import android.net.Network;
import android.net.NetworkCapabilities;
import android.net.NetworkRequest;
import android.os.Build;
import android.util.Log;

/**
 * Bindet den gesamten Datenverkehr der App an das WLAN.
 *
 * Hintergrund: Das WLAN des Mikroskops hat keinen Internetzugang. Android leitet
 * Verbindungen dann gerne über die mobilen Daten um, und die App erreicht das
 * Mikroskop nicht. Mit dieser Klasse laufen alle Verbindungen der App (Stream,
 * Steuerbefehle, Status) immer über das WLAN – auch ohne Internet.
 */
public class WifiBinder {

    public interface Listener {
        void onWifiChanged(boolean bound);
    }

    private static final String TAG = "WifiBinder";

    private final ConnectivityManager cm;
    private final Listener listener;
    private ConnectivityManager.NetworkCallback callback;
    private volatile boolean bound = false;

    public WifiBinder(Context context, Listener listener) {
        this.cm = (ConnectivityManager) context.getApplicationContext()
                .getSystemService(Context.CONNECTIVITY_SERVICE);
        this.listener = listener;
    }

    public boolean isBound() {
        return bound;
    }

    public void start() {
        if (cm == null || callback != null) return;

        NetworkRequest request = new NetworkRequest.Builder()
                .addTransportType(NetworkCapabilities.TRANSPORT_WIFI)
                // Wichtig: Kein Internet verlangen, das Mikroskop-WLAN hat keins.
                .removeCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
                .build();

        callback = new ConnectivityManager.NetworkCallback() {
            @Override
            public void onAvailable(Network network) {
                bind(network);
                bound = true;
                Log.i(TAG, "An WLAN gebunden: " + network);
                if (listener != null) listener.onWifiChanged(true);
            }

            @Override
            public void onLost(Network network) {
                bind(null);
                bound = false;
                Log.i(TAG, "WLAN verloren");
                if (listener != null) listener.onWifiChanged(false);
            }
        };

        try {
            // requestNetwork hält das WLAN auch ohne Internet aktiv.
            cm.requestNetwork(request, callback);
        } catch (SecurityException e) {
            Log.w(TAG, "requestNetwork nicht erlaubt, nutze registerNetworkCallback", e);
            cm.registerNetworkCallback(request, callback);
        }
    }

    public void stop() {
        if (cm == null || callback == null) return;
        try {
            cm.unregisterNetworkCallback(callback);
        } catch (IllegalArgumentException ignored) {
        }
        callback = null;
        bind(null);
        bound = false;
    }

    @SuppressWarnings("deprecation")
    private void bind(Network network) {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            cm.bindProcessToNetwork(network);
        } else {
            ConnectivityManager.setProcessDefaultNetwork(network);
        }
    }
}
