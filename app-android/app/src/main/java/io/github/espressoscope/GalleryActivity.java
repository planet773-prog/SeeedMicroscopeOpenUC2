package io.github.espressoscope;

import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.widget.GridView;
import android.widget.Toast;

import java.io.File;
import java.util.ArrayList;
import java.util.Arrays;

import androidx.appcompat.app.AppCompatActivity;
import androidx.core.content.FileProvider;

public class GalleryActivity extends AppCompatActivity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_gallery);
        setTitle(R.string.title_gallery);

        GridView gridView = findViewById(R.id.gridView);
        ArrayList<String> images = new ArrayList<>();

        File[] files = getFilesDir().listFiles((dir, name) -> name.endsWith(".jpg"));
        if (files != null) {
            // Neueste zuerst
            Arrays.sort(files, (a, b) -> Long.compare(b.lastModified(), a.lastModified()));
            for (File f : files) images.add(f.getAbsolutePath());
        }

        if (images.isEmpty()) {
            Toast.makeText(this, R.string.gallery_empty, Toast.LENGTH_LONG).show();
        }

        gridView.setAdapter(new ImageAdapter(this, images));
        gridView.setOnItemClickListener((parent, view, position, id) -> {
            File f = new File(images.get(position));
            Uri uri = FileProvider.getUriForFile(this, getPackageName() + ".fileprovider", f);
            Intent view_ = new Intent(Intent.ACTION_VIEW);
            view_.setDataAndType(uri, "image/jpeg");
            view_.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
            try {
                startActivity(view_);
            } catch (Exception e) {
                Toast.makeText(this, R.string.err_no_viewer, Toast.LENGTH_SHORT).show();
            }
        });
    }
}
