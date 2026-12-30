<?xml version="1.0" encoding="utf-8"?>
<TS version="2.1" language="en_US">
  <context>
    <name>app</name>
    <message>
      <source>app.window_title</source>
      <translation>{product_name} {version}</translation>
    </message>
    <message>
      <source>app.main.empty_state</source>
      <translation>No file open</translation>
    </message>
    <message>
      <source>app.menu.file</source>
      <translation>File</translation>
    </message>
    <message>
      <source>app.menu.language</source>
      <translation>Language</translation>
    </message>
    <message>
      <source>app.menu.view</source>
      <translation>View</translation>
    </message>
    <message>
      <source>app.menu.device</source>
      <translation>Device</translation>
    </message>
    <message>
      <source>app.menu.theme</source>
      <translation>Theme</translation>
    </message>
    <message><source>app.menu.tools</source><translation>Tools</translation></message>
    <message><source>app.sleep.title</source><translation>Sleep analysis</translation></message>
    <message><source>app.pro.locked_feature</source><translation>{feature} (Pro unlock)</translation></message>
    <message><source>app.menu.help</source><translation>Help</translation></message>
    <message><source>app.help.guide</source><translation>Feature guide</translation></message>
    <message><source>app.help.about</source><translation>About and support</translation></message>
    <message><source>app.help.close</source><translation>Close</translation></message>
    <message><source>app.help.version</source><translation>Version {version}</translation></message>
    <message><source>app.help.description</source><translation>BoundFree-EEG/ECoG is a research application for acquiring and analyzing scalp electroencephalography (EEG) and electrocorticography (ECoG). It supports live viewing, file playback, signal processing, event markers, and synchronized video.</translation></message>
    <message><source>app.help.support</source><translation>Contact and support</translation></message>
    <message><source>app.help.email</source><translation>Technical support and licensing</translation></message>
    <message><source>app.help.feedback</source><translation>Report an issue on GitHub</translation></message>
    <message><source>app.help.feedback_hint</source><translation>Include the software version and steps to reproduce the issue. Keep raw recordings, participant information, and license keys out of public reports.</translation></message>
    <message><source>app.help.topic.files</source><translation>Files and playback</translation></message>
    <message><source>app.help.body.files</source><translation>Use File to open an EEG data file or a device recording folder. For recordings with multiple streams, select the stream you want to view.&#10;Use the controls below the waveform to play, adjust playback speed, or seek. While paused, drag the waveform to browse earlier or later sections.</translation></message>
    <message><source>app.help.topic.waveform</source><translation>Waveform viewer</translation></message>
    <message><source>app.help.body.waveform</source><translation>Adjust the time window and amplitude above the waveform. Enable automatic amplitude scaling to fit the display to the signal.&#10;In the viewer, Ctrl + scroll zooms in time, Shift + scroll changes the displayed amplitude, and scrolling alone moves through channels. Display changes leave the original data intact.</translation></message>
    <message><source>app.help.topic.channels</source><translation>Channels and filters</translation></message>
    <message><source>app.help.body.channels</source><translation>In Channels, select the channels to show. Each row has independent low-pass, high-pass, and notch settings and switches. The notch supports harmonics up to 50 times the fundamental, with only frequencies below Nyquist applied.&#10;Use Tools → Waveform preview settings to select raw or processed display data, a reference, and a processing mode. Filter preview is available in the base edition.</translation></message>
    <message><source>app.help.topic.analysis</source><translation>Spectral analysis</translation></message>
    <message><source>app.help.body.analysis</source><translation>The Analysis panel uses the current waveform window and preview data. Power spectral density shows how power is distributed across frequencies. You can also switch to the FFT amplitude spectrum. The STFT spectrogram shows how frequency content changes over time.&#10;Coherence compares two channels across frequencies. Select channels and adjust the displayed frequency range in the relevant tab.&#10;With the ICA entitlement, select Tools → ICA component separation to analyze a file, a raw waveform segment, or device data in a separate window.</translation></message>
    <message><source>app.help.body.markers</source><translation>In Analysis → Event markers, turn on Marker mode, then click the waveform and enter a label. This tab also lets you view timestamps, edit labels, delete markers, and export markers as CSV.&#10;Markers within an exported EEG segment are saved along with the segment.</translation></message>
    <message><source>app.help.topic.device</source><translation>Devices and recording</translation></message>
    <message><source>app.help.body.device</source><translation>Open the connection window from Device. Choose the simulator or the connection type for your hardware, then connect to view live waveforms.&#10;Use the recording controls to choose a save location and start recording. Freezing the live display leaves acquisition and raw recording running. After stopping and saving, open the recording folder from File to replay it.</translation></message>
    <message><source>app.help.topic.export</source><translation>Data export and Pro</translation></message>
    <message><source>app.help.body.export</source><translation>Under File → Export segment, choose the time range, output format (EDF, HDF5, or CSV), and data type, then choose where to save the file. Raw data is the default.&#10;Filtered data export is a Pro feature. The option is disabled until you activate a separate Pro license under Help → Activate Pro. Preview, analysis, and raw data export remain available.</translation></message>
    <message><source>app.help.body.video</source><translation>Open a synchronized video from File. Offset is the signal time of the first video frame, in seconds. Enter +2 if the video started 2 seconds after the recording, or −2 if it started 2 seconds earlier. Select Apply to align the timelines. Video position and speed follow signal playback.&#10;Drag the Video sync title bar or select Pop out to open a separate window. To dock it again, drag the title bar below the waveform or select Dock.</translation></message>
    <message><source>app.help.topic.interface</source><translation>Interface and resources</translation></message>
    <message><source>app.help.body.interface</source><translation>Use View to show or hide the Channels, Analysis, and Video panels. Use Language and Theme to change the interface language and switch between light and dark.&#10;The CPU and memory bars by the waveform toolbar show system-wide use. Green means up to 50%, orange means over 50% through 80%, and red means over 80%. If usage stays high, try a shorter time window or pause analysis you do not need.</translation></message>
    <message>
      <source>app.theme.light</source>
      <translation>Light</translation>
    </message>
    <message>
      <source>app.theme.dark</source>
      <translation>Dark</translation>
    </message>
    <message>
      <source>app.view.channels</source>
      <translation>Channels panel</translation>
    </message>
    <message>
      <source>app.view.markers</source>
      <translation>Markers panel</translation>
    </message>
    <message>
      <source>app.view.analysis</source>
      <translation>Analysis panel</translation>
    </message>
    <message>
      <source>app.view.video</source>
      <translation>Video panel</translation>
    </message>
    <message>
      <source>app.status.mode.idle</source>
      <translation>Idle</translation>
    </message>
    <message>
      <source>app.status.mode.playback</source>
      <translation>Playback</translation>
    </message>
    <message>
      <source>app.status.mode.recording</source>
      <translation>Recording</translation>
    </message>
    <message>
      <source>app.action.open</source>
      <translation>Open Data File…</translation>
    </message>
    <message>
      <source>app.action.quit</source>
      <translation>Quit</translation>
    </message>
    <message>
      <source>app.dialog.open_title</source>
      <translation>Open Data File</translation>
    </message>
    <message>
      <source>app.dialog.open_filter</source>
      <translation>EEG files (*.csv *.h5 *.hdf5 manifest.json *.edf *.bdf *.vhdr *.set *.fif);;All files (*)</translation>
    </message>
    <message>
      <source>app.browser.previous</source>
      <translation>Previous window</translation>
    </message>
    <message>
      <source>app.browser.next</source>
      <translation>Next window</translation>
    </message>
    <message>
      <source>app.browser.position</source>
      <translation>Start</translation>
    </message>
    <message>
      <source>app.browser.window</source>
      <translation>Window</translation>
    </message>
    <message>
      <source>app.browser.amplitude</source>
      <translation>Amplitude</translation>
    </message>
    <message>
      <source>app.browser.channels</source>
      <translation>Channels</translation>
    </message>
    <message>
      <source>app.status.ready</source>
      <translation>Ready</translation>
    </message>
    <message>
      <source>app.status.sidecar_connecting</source>
      <translation>Connecting sidecar</translation>
    </message>
    <message>
      <source>app.status.sidecar_connected</source>
      <translation>Sidecar connected</translation>
    </message>
    <message>
      <source>app.status.sidecar_failed</source>
      <translation>Sidecar connection failed: {error}</translation>
    </message>
    <message>
      <source>app.status.file_opening</source>
      <translation>Opening {path}</translation>
    </message>
    <message>
      <source>app.status.file_failed</source>
      <translation>Could not open file: {error}</translation>
    </message>
    <message>
      <source>app.status.file_opened</source>
      <translation>{format} | {fs} Hz | {n_channels} channels</translation>
    </message>
    <message>
      <source>app.status.file_window</source>
      <translation>{format} | {t0}-{t1} s | +/-{amplitude} uV | {n_visible} visible channels</translation>
    </message>
    <message>
      <source>app.processing.reference</source>
      <translation>Reference</translation>
    </message>
    <message>
      <source>app.processing.ref.raw</source>
      <translation>Raw</translation>
    </message>
    <message>
      <source>app.processing.ref.car</source>
      <translation>CAR</translation>
    </message>
    <message>
      <source>app.processing.ref.bipolar</source>
      <translation>Bipolar</translation>
    </message>
    <message>
      <source>app.processing.notch</source>
      <translation>Notch</translation>
    </message>
    <message>
      <source>app.processing.harmonics</source>
      <translation>Harmonics</translation>
    </message>
    <message>
      <source>app.processing.bandpass</source>
      <translation>Bandpass</translation>
    </message>
    <message>
      <source>app.processing.panel</source>
      <translation>Preprocessing</translation>
    </message>
    <message>
      <source>app.processing.apply_to_selected</source>
      <translation>Apply to Selected</translation>
    </message>
    <message>
      <source>app.processing.clear_per_channel</source>
      <translation>Clear Per-Channel</translation>
    </message>
    <message>
      <source>app.language.zh_CN</source>
      <translation>Simplified Chinese</translation>
    </message>
    <message>
      <source>app.language.zh_TW</source>
      <translation>Traditional Chinese</translation>
    </message>
    <message>
      <source>app.language.en_US</source>
      <translation>English</translation>
    </message>
    <message>
      <source>app.language.ja_JP</source>
      <translation>Japanese</translation>
    </message>
    <message>
      <source>app.language.pseudo</source>
      <translation>Pseudo</translation>
    </message>
    <message>
      <source>error.protocol.invalid_json</source>
      <translation>Protocol message is not valid JSON</translation>
    </message>
    <message>
      <source>error.protocol.missing_field</source>
      <translation>Protocol message is missing field: {field}</translation>
    </message>
    <message>
      <source>error.protocol.unknown_method</source>
      <translation>Unknown protocol method: {method}</translation>
    </message>
    <message>
      <source>error.protocol.version_mismatch</source>
      <translation>Protocol version mismatch, expected {expected}, got {actual}</translation>
    </message>
    <message>
      <source>error.protocol.invalid_params</source>
      <translation>Invalid protocol parameter: {field}, {reason}</translation>
    </message>
    <message>
      <source>error.file.not_found</source>
      <translation>File does not exist: {path}</translation>
    </message>
    <message>
      <source>error.reader.unsupported_format</source>
      <translation>Unsupported file format: {path}, suffix {suffix}</translation>
    </message>
    <message><source>error.csv.marker_table</source><translation>CSV is an event marker table, not continuous signal data: {path}.</translation></message>
    <message><source>error.csv.missing_time_column</source><translation>CSV is missing the time_s time column: {path}.</translation></message>
    <message><source>error.csv.no_signal_columns</source><translation>CSV has no signal columns: {path}.</translation></message>
    <message><source>error.csv.invalid_signal_value</source><translation>CSV signal value is invalid: {path}, column {column}, data row {row}.</translation></message>
    <message><source>error.csv.invalid_time_axis</source><translation>CSV time axis is invalid; time_s values must be finite and strictly increasing: {path}.</translation></message>
    <message><source>error.csv.no_samples</source><translation>CSV contains no signal samples: {path}.</translation></message>

    <message>
      <source>error.reader.open_failed</source>
      <translation>Reader failed: {reason}</translation>
    </message>
    <message>
      <source>error.reader.optional_dependency_missing</source>
      <translation>Reader needs optional dependency {dependency}: {path} ({reason})</translation>
    </message>
    <message>
      <source>error.reader.session_not_found</source>
      <translation>File session does not exist: {handle}</translation>
    </message>
    <message>
      <source>error.reader.slice_out_of_range</source>
      <translation>Slice is outside file duration: {handle}, {t0}-{t1}, duration {duration}</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_start_failed</source>
      <translation>Could not start sidecar: {reason}</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_timeout</source>
      <translation>Sidecar operation timed out: {operation}, {timeout_ms} ms</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_exited</source>
      <translation>Sidecar exited unexpectedly with code: {exit_code}</translation>
    </message>
    <message>
      <source>error.sidecar.initialization_failed</source>
      <translation>Sidecar initialization failed: {reason}</translation>
    </message>
    <message>
      <source>error.license.missing</source>
      <translation>Offline license file is missing: {path}</translation>
    </message>
    <message>
      <source>error.license.invalid_signature</source>
      <translation>Offline license signature is invalid: {reason}</translation>
    </message>
    <message>
      <source>error.license.expired</source>
      <translation>Offline license expired at: {expires_at}</translation>
    </message>
    <message>
      <source>error.license.clock_rollback</source>
      <translation>The computer clock is earlier than last time. Correct the time and reopen the app. Last used: {last_seen_utc}; current time: {current_utc}.</translation>
    </message>
    <message>
      <source>error.license.clock_state_missing</source>
      <translation>The local license record has a problem. Connect to automatically retrieve your license again, or contact your administrator if you cannot connect.</translation>
    </message>
    <message>
      <source>error.license.clock_state_corrupted</source>
      <translation>The local license record has a problem. Connect to automatically retrieve your license again, or contact your administrator if you cannot connect.</translation>
    </message>
    <message>
      <source>error.license.clock_state_write_failed</source>
      <translation>Cannot save the license. Check that your user folder is writable.</translation>
    </message>
    <message>
      <source>error.license.save_failed</source>
      <translation>Cannot save the license. Check that your user folder is writable.</translation>
    </message>
    <message>
      <source>error.internal.unexpected</source>
      <translation>Internal error: {operation}</translation>
    </message>
    <message>
      <source>app.analysis.panel</source>
      <translation>Analysis</translation>
    </message>
    <message>
      <source>app.analysis.psd</source>
      <translation>PSD</translation>
    </message>
    <message>
      <source>app.analysis.fft</source>
      <translation>FFT amplitude</translation>
    </message>
    <message>
      <source>app.analysis.stft</source>
      <translation>STFT</translation>
    </message>
    <message>
      <source>app.analysis.trend</source>
      <translation>Band power trend</translation>
    </message>
    <message>
      <source>app.analysis.coherence</source>
      <translation>Coherence</translation>
    </message>
    <message>
      <source>app.analysis.db</source>
      <translation>PSD (dB)</translation>
    </message>
    <message>
      <source>app.analysis.psd_unit</source>
      <translation>PSD (uV^2/Hz)</translation>
    </message>
    <message>
      <source>app.analysis.welch</source>
      <translation>Welch PSD</translation>
    </message>
    <message>
      <source>app.analysis.db_display</source>
      <translation>dB</translation>
    </message>
    <message>
      <source>app.analysis.high_time</source>
      <translation>High time</translation>
    </message>
    <message>
      <source>app.analysis.balanced</source>
      <translation>Balanced</translation>
    </message>
    <message>
      <source>app.analysis.high_frequency</source>
      <translation>High frequency</translation>
    </message>
    <message>
      <source>error.analysis.same_channel</source>
      <translation>Select two different channels.</translation>
    </message>
    <message>
      <source>error.analysis.failed</source>
      <translation>Analysis failed.</translation>
    </message>
    <message>
      <source>error.analysis.invalid_input</source>
      <translation>Analysis input is invalid.</translation>
    </message>
    <message>
      <source>error.analysis.invalid_channel</source>
      <translation>Analysis channel is invalid.</translation>
    </message>
    <message>
      <source>app.analysis.amplitude</source>
      <translation>Amplitude (uV)</translation>
    </message>
    <message>
      <source>app.analysis.time</source>
      <translation>Time (s)</translation>
    </message>
    <message>
      <source>app.analysis.frequency</source>
      <translation>Frequency (Hz)</translation>
    </message>
    <message>
      <source>app.analysis.empty</source>
      <translation>No analysis data</translation>
    </message>
    <message><source>app.playback.play</source><translation>Play</translation></message>
    <message><source>app.playback.pause</source><translation>Pause</translation></message>
    <message><source>app.processing.move_panel</source><translation>Drag the handle to move the panel. Drag it to the lower-right dock, double-click the handle, or press Home to return it.</translation></message>
    <message><source>app.playback.speed</source><translation>Speed</translation></message>
    <message><source>app.marker.mode</source><translation>Marker mode</translation></message>
    <message><source>app.marker.mode_tooltip</source><translation>Click the waveform to add an event marker</translation></message>
    <message><source>app.marker.panel</source><translation>Event markers</translation></message>
    <message><source>app.marker.time</source><translation>Time (s)</translation></message>
    <message><source>app.marker.label</source><translation>Label</translation></message>
    <message><source>app.marker.color</source><translation>Color</translation></message>
    <message><source>app.marker.delete</source><translation>Delete selected</translation></message>
    <message><source>app.marker.clear</source><translation>Clear all</translation></message>
    <message><source>app.marker.export</source><translation>Export CSV</translation></message>
    <message><source>app.marker.add_title</source><translation>Add marker</translation></message>
    <message><source>app.marker.add_prompt</source><translation>Time: {time} s; enter a label (optional)</translation></message>
    <message><source>app.video.dock</source><translation>Dock</translation></message>
    <message><source>app.video.undock</source><translation>Pop out</translation></message>
    <message><source>app.video.hide</source><translation>Hide video panel</translation></message>
    <message><source>app.video.drag_hint</source><translation>Drag the title bar to move the video window. Drop it below the waveform to dock.</translation></message>
    <message><source>app.video.panel</source><translation>Video sync</translation></message>
    <message><source>app.video.open</source><translation>Open video</translation></message>
    <message><source>app.video.offset</source><translation>Offset</translation></message>
    <message><source>app.video.offset_tooltip</source><translation>EEG time corresponding to the first video frame</translation></message>
    <message><source>app.video.apply</source><translation>Apply</translation></message>
    <message><source>app.video.apply_tooltip</source><translation>Apply the offset and synchronize to the current EEG time</translation></message>
    <message><source>app.video.not_loaded</source><translation>No video loaded</translation></message>
    <message><source>app.video.filter</source><translation>Video files (*.mp4 *.avi *.mov *.mkv *.wmv *.m4v);;All files (*)</translation></message>
    <message><source>app.video.loaded</source><translation>Video loaded: {name}</translation></message>
    <message><source>app.video.offset_applied</source><translation>Video offset applied: {offset} s</translation></message>
    <message><source>app.video.load_failed</source><translation>Could not load video: {detail}</translation></message>
    <message><source>app.record.start</source><translation>Start recording</translation></message>
    <message><source>app.record.stop</source><translation>Stop recording</translation></message>
    <message><source>app.record.started</source><translation>Recording started</translation></message>
    <message><source>app.record.completed</source><translation>Recording completed: {samples} samples</translation></message>
    <message><source>app.record.no_file</source><translation>Open an EEG file first</translation></message>
    <message><source>app.record.metadata</source><translation>Recording metadata</translation></message>
    <message><source>app.record.animal_id</source><translation>Animal ID</translation></message>
    <message><source>app.record.exp_type</source><translation>Experiment type</translation></message>
    <message><source>app.record.notes</source><translation>Notes</translation></message>
    <message><source>app.record.output_dir</source><translation>Select recording directory</translation></message>
    <message><source>app.record.status</source><translation>REC {elapsed}; samples {samples}; dropped {dropped}</translation></message>
    <message><source>app.record.low_disk</source><translation>Disk space below 500 MiB; REC {elapsed}; samples {samples}; dropped {dropped}</translation></message>
    <message><source>app.export.action</source><translation>Export segment</translation></message>
    <message><source>app.export.format</source><translation>Output format</translation></message>
    <message><source>app.export.data</source><translation>Output data</translation></message>
    <message><source>app.export.raw</source><translation>Raw data</translation></message>
    <message><source>app.export.filtered</source><translation>Filtered data</translation></message>
    <message><source>app.export.format_mismatch</source><translation>Use a file extension that matches {format}.</translation></message>
    <message><source>app.signal.preview_settings</source><translation>Waveform preview settings</translation></message>
    <message><source>app.pro.activate</source><translation>Activate Pro</translation></message>
    <message><source>app.pro.activated</source><translation>Pro is active.</translation></message>
    <message><source>app.pro.unconfigured</source><translation>This build cannot activate Pro. Contact your administrator for a Pro-enabled installer.</translation></message>
    <message><source>error.export.pro_required</source><translation>Pro feature</translation></message>
    <message><source>error.analysis.pro_required</source><translation>Pro feature</translation></message>
    <message><source>app.brand.wordmark</source><translation>BoundFree</translation></message>
    <message><source>app.ica.title</source><translation>ICA component separation</translation></message>
    <message><source>app.ica.use_browser</source><translation>Use raw waveform segment</translation></message>
    <message><source>app.export.title</source><translation>Export EEG segment</translation></message>
    <message><source>app.export.start</source><translation>Start time (s)</translation></message>
    <message><source>app.export.end</source><translation>End time (s)</translation></message>
    <message><source>app.export.filter</source><translation>EDF (*.edf);;HDF5 (*.h5 *.hdf5);;CSV (*.csv)</translation></message>
    <message><source>app.export.running</source><translation>Exporting segment</translation></message>
    <message><source>app.export.completed</source><translation>Export completed: {path}</translation></message>
    <message><source>error.ipc.invalid_frame</source><translation>Invalid sidecar frame: {reason}</translation></message>
    <message><source>error.record.invalid_state</source><translation>Recording is unavailable in state {state}</translation></message>
    <message><source>error.record.session_not_found</source><translation>Recording session not found: {handle}</translation></message>
    <message><source>error.record.open_failed</source><translation>Could not create recording files in {path}: {reason}</translation></message>
    <message><source>error.record.invalid_chunk</source><translation>Invalid recording chunk: {reason}</translation></message>
    <message><source>error.record.writer_failed</source><translation>Recording session {handle} failed: {reason}</translation></message>
    <message><source>error.record.close_timeout</source><translation>Recording session {handle} did not close within {timeout_ms} ms</translation></message>
    <message><source>error.export.invalid_range</source><translation>Export range {t0}–{t1} s exceeds duration {duration} s</translation></message>
    <message><source>error.export.unsupported_format</source><translation>Export path {path} has unsupported format {suffix}</translation></message>
    <message><source>error.export.busy</source><translation>Another export is already running</translation></message>
    <message><source>error.export.failed</source><translation>Segment export to {path} failed: {reason}</translation></message>
    <message><source>app.license.title</source><translation>BoundFree-EEG/ECoG Offline License</translation></message>
    <message><source>app.license.prompt</source><translation>Machine ID: {machine_id}&#10;&#10;Current status: {error}&#10;&#10;Enter the offline license key:</translation></message>
    <message><source>app.license.save_failed</source><translation>The license is valid, but the license file could not be saved.</translation></message>
    <message><source>app.license.activated</source><translation>The offline license is activated.</translation></message>
    <message><source>app.activation.title</source><translation>Activate BoundFree-EEG/ECoG</translation></message>
    <message><source>app.activation.revoked_on_server</source><translation>Your administrator disabled this license. Activate again to continue.</translation></message>
    <message><source>app.activation.machine_id_label</source><translation>Machine ID</translation></message>
    <message><source>app.activation.copy</source><translation>Copy</translation></message>
    <message><source>app.activation.copied</source><translation>Copied</translation></message>
    <message><source>app.activation.request</source><translation>Request license</translation></message>
    <message><source>app.activation.org_name</source><translation>Organization or contact (optional)</translation></message>
    <message><source>app.activation.approval_hint</source><translation>The app activates automatically after administrator approval.</translation></message>
    <message><source>app.activation.offline_section</source><translation>No connection? Use an offline license</translation></message>
    <message><source>app.activation.offline_license_label</source><translation>Offline license</translation></message>
    <message><source>app.activation.paste_placeholder</source><translation>Paste the license from your administrator</translation></message>
    <message><source>app.activation.activate_btn</source><translation>Activate</translation></message>
    <message><source>app.activation.activated</source><translation>Activated. Your license is valid until {expires_at}.</translation></message>
    <message><source>app.activation.status_waiting</source><translation>Request sent. Waiting for administrator approval. The app activates automatically once approved, and you can close it and check again next time you open it.</translation></message>
    <message><source>app.activation.status_refresh</source><translation>Check now</translation></message>
    <message><source>app.activation.retry</source><translation>Retry</translation></message>
    <message><source>app.activation.network_unavailable</source><translation>Cannot reach the license server. Check your connection and retry, or use an offline license.</translation></message>
    <message><source>app.activation.registering</source><translation>Submitting request…</translation></message>
    <message><source>app.activation.activating</source><translation>Activating…</translation></message>
    <message><source>app.activation.checking</source><translation>Checking license status…</translation></message>
    <message><source>app.activation.status_expired</source><translation>Your license has expired. Ask your administrator to renew it, then select Check now.</translation></message>
    <message><source>app.activation.status_revoked</source><translation>Your administrator disabled your license. Contact them with any questions.</translation></message>
    <message><source>app.activation.status_rejected</source><translation>Your request was rejected. Contact your administrator with any questions.</translation></message>
    <message><source>app.activation.invalid_key</source><translation>Invalid license. Make sure you copied the entire text.</translation></message>
    <message><source>app.activation.local_expired</source><translation>This license expired on {expires_at}.</translation></message>
    <message><source>app.activation.wrong_machine</source><translation>This license belongs to another computer and cannot be used here.</translation></message>
    <message><source>app.activation.empty_license</source><translation>Paste your license first.</translation></message>
    <message><source>app.activation.machine_id_unavailable</source><translation>Cannot read this computer’s machine ID, so activation is unavailable. Contact your administrator.</translation></message>
    <message><source>app.activation.status_machine_already_bound</source><translation>This computer is linked to another license. Contact your administrator.</translation></message>
    <message><source>app.activation.request_failed</source><translation>The request failed. Try again later.</translation></message>
    <message><source>app.activation.error_signing_failed</source><translation>The server cannot issue a license right now. Contact your administrator.</translation></message>
    <message><source>app.activation.error_invalid_machine_id</source><translation>This computer’s machine ID is invalid. Contact your administrator.</translation></message>
    <message><source>app.activation.error_rate_limited</source><translation>Too many attempts. Try again in {retry_after} seconds.</translation></message>
    <message><source>app.browser.auto_amplitude</source><translation>Auto amplitude</translation></message>
    <message><source>app.processing.per_channel</source><translation>Per-channel bandpass</translation></message>
    <message><source>app.processing.inherit</source><translation>Inherit global</translation></message>
    <message><source>app.processing.disabled</source><translation>Disabled</translation></message>
    <message><source>app.processing.enabled</source><translation>Enabled</translation></message>
    <message><source>app.processing.low</source><translation>Low</translation></message>
    <message><source>app.processing.high</source><translation>High</translation></message>
    <message><source>app.processing.invalid_range</source><translation>Require 0 &lt; low &lt; high &lt; {nyquist} Hz</translation></message>
    <message><source>app.status.file_window_auto</source><translation>{format} | {t0}-{t1} s | Auto amplitude | {n_visible} visible channels</translation></message>
    <message><source>app.record.browse</source><translation>Browse…</translation></message>
    <message><source>app.record.cancel</source><translation>Cancel</translation></message>
    <message><source>app.record.directory_invalid</source><translation>Choose an existing writable folder.</translation></message>
    <message><source>app.analysis.pending</source><translation>Calculating…</translation></message>
    <message><source>app.analysis.ready</source><translation>Analysis ready</translation></message>
    <message><source>app.analysis.failed</source><translation>Analysis failed: {reason}</translation></message>
    <message><source>app.analysis.context</source><translation>{channel} · {start}–{end} s</translation></message>
    <message><source>app.analysis.trend_unit</source><translation>Band power (µV²)</translation></message>
    <message><source>app.analysis.band_legend</source><translation>{band}: {low}–{high} Hz</translation></message>
    <message><source>app.analysis.db_unit</source><translation>PSD (dB re 1 µV²/Hz)</translation></message>
    <message><source>app.analysis.color_range</source><translation>{min}–{max} dB re 1 µV²/Hz</translation></message>
    <message><source>app.analysis.band</source><translation>Band</translation></message>
    <message>
      <source>app.processing.scope</source>
      <translation>Applies to waveforms and all analyses</translation>
    </message>
    <message>
      <source>app.processing.reference_section</source>
      <translation>Re-reference</translation>
    </message>
    <message>
      <source>app.processing.default_scope</source>
      <translation>Default for all channels</translation>
    </message>
    <message>
      <source>app.processing.automatic</source>
      <translation>Changes automatically update waveforms and analyses</translation>
    </message>
    <message>
      <source>app.processing.notch_band</source>
      <translation>Notch frequency {index}</translation>
    </message>
    <message>
      <source>app.workspace.waveform</source>
      <translation>Waveforms</translation>
    </message>
    <message>
      <source>app.analysis.channel_a</source>
      <translation>Channel A</translation>
    </message>
    <message>
      <source>app.analysis.channel_b</source>
      <translation>Channel B</translation>
    </message>
    <message>
      <source>app.analysis.frequency_limit</source>
      <translation>Frequency limit</translation>
    </message>
    <message>
      <source>app.processing.notch_summary</source>
      <translation>Notch {frequencies} Hz</translation>
    </message>
    <message>
      <source>app.processing.bandpass_summary</source>
      <translation>Bandpass {low}–{high} Hz</translation>
    </message>
    <message>
      <source>app.processing.overrides_summary</source>
      <translation>{count} channel overrides</translation>
    </message>
    <message>
      <source>app.processing.harmonics_summary</source>
      <translation>Harmonics up to {multiple}×</translation>
    </message>
    <message>
      <source>app.status.signal_info</source>
      <translation>{format} · {channels} visible channels · {fs} Hz</translation>
    </message>
    <message>
      <source>app.signal.data</source>
      <translation>Data</translation>
    </message>
    <message>
      <source>app.signal.raw</source>
      <translation>Raw waveform</translation>
    </message>
    <message>
      <source>app.signal.processed</source>
      <translation>Processed waveform</translation>
    </message>
    <message>
      <source>app.signal.mode_hint</source>
      <translation>Switch the waveform and analysis input. Filter and reference settings are retained.</translation>
    </message>
    <message>
      <source>app.export.choose_path</source>
      <translation>Choose save location…</translation>
    </message>
    <message>
      <source>app.export.range_hint</source>
      <translation>End time must be later than start time.</translation>
    </message>
    <message>
      <source>app.export.raw_hint</source>
      <translation>Export raw data with the original channels, without re-referencing or filtering.</translation>
    </message>
    <message>
      <source>app.export.processed_hint</source>
      <translation>Export using the current processing settings and output channel names. Channel visibility and display scale do not affect the export.</translation>
    </message>
    <message>
      <source>app.separation.help</source>
      <translation>Help and recording details</translation>
    </message>
    <message>
      <source>app.separation.rerun</source>
      <translation>Run again</translation>
    </message>
    <message>
      <source>app.separation.rerun_help</source>
      <translation>Recalculate this interval, replacing the current results and manual labels.</translation>
    </message>
    <message>
      <source>app.separation.example_help</source>
      <translation>Apply example classifications with undo support.</translation>
    </message>
    <message>
      <source>app.separation.next_export</source>
      <translation>Reviewed. Export the results or run again.</translation>
    </message>
    <message>
      <source>app.separation.title</source>
      <translation>EEG / EOG / EMG separation</translation>
    </message>
    <message>
      <source>app.separation.subtitle</source>
      <translation>Review EEG candidates and eye estimates; inspect muscle contributions.</translation>
    </message>
    <message>
      <source>app.separation.back</source>
      <translation>Back to browsing</translation>
    </message>
    <message>
      <source>app.separation.open</source>
      <translation>Open Data File…</translation>
    </message>
    <message>
      <source>app.separation.no_source</source>
      <translation>No recording open</translation>
    </message>
    <message>
      <source>app.separation.source_summary</source>
      <translation>{file}
{channels} channels · {seconds} s</translation>
    </message>
    <message>
      <source>app.separation.range</source>
      <translation>Analysis interval · start / duration (5–120 s)</translation>
    </message>
    <message>
      <source>app.separation.start_time</source>
      <translation>Analysis start time</translation>
    </message>
    <message>
      <source>app.separation.duration</source>
      <translation>Analysis duration</translation>
    </message>
    <message>
      <source>app.separation.roles_help</source>
      <translation>Assign every channel. Use at least 2 observations. References provide clues and are excluded from the mixture. Select multiple channels to set their roles in bulk.</translation>
    </message>
    <message>
      <source>app.separation.channel</source>
      <translation>Channel</translation>
    </message>
    <message>
      <source>app.separation.role</source>
      <translation>Role</translation>
    </message>
    <message>
      <source>app.separation.role_0</source>
      <translation>Unconfirmed</translation>
    </message>
    <message>
      <source>app.separation.role_1</source>
      <translation>Observation</translation>
    </message>
    <message>
      <source>app.separation.role_2</source>
      <translation>Eye reference</translation>
    </message>
    <message>
      <source>app.separation.role_3</source>
      <translation>Muscle reference</translation>
    </message>
    <message>
      <source>app.separation.role_4</source>
      <translation>Exclude</translation>
    </message>
    <message>
      <source>app.separation.bulk</source>
      <translation>Apply role</translation>
    </message>
    <message>
      <source>app.separation.advanced</source>
      <translation>Sample rate and notch</translation>
    </message>
    <message>
      <source>app.separation.notch_off</source>
      <translation>Notch off</translation>
    </message>
    <message>
      <source>app.separation.notch</source>
      <translation>Line-noise notch</translation>
    </message>
    <message>
      <source>app.separation.output_rate</source>
      <translation>Output sample rate</translation>
    </message>
    <message>
      <source>app.separation.preview_title</source>
      <translation>Group waveforms</translation>
    </message>
    <message>
      <source>app.separation.amplitude_mode</source>
      <translation>Amplitude scale</translation>
    </message>
    <message>
      <source>app.separation.amplitude_shared</source>
      <translation>Shared scale</translation>
    </message>
    <message>
      <source>app.separation.amplitude_individual</source>
      <translation>Fit each group</translation>
    </message>
    <message>
      <source>app.separation.amplitude_zoom</source>
      <translation>Display zoom</translation>
    </message>
    <message>
      <source>app.separation.amplitude_help_shared</source>
      <translation>All groups use the same µV scale for direct amplitude comparison. Zoom changes only the display.</translation>
    </message>
    <message>
      <source>app.separation.amplitude_help_individual</source>
      <translation>Each group scales separately; heights cannot be compared.</translation>
    </message>
    <message>
      <source>app.separation.peak_to_peak</source>
      <translation>Peak-to-peak {value} µV</translation>
    </message>
    <message>
      <source>app.separation.small_wave</source>
      <translation>Small waveform: zoom in to inspect</translation>
    </message>
    <message>
      <source>app.separation.clipped_wave</source>
      <translation>Some waveforms exceed the display range; reduce the zoom</translation>
    </message>
    <message>
      <source>app.separation.splitter_help</source>
      <translation>Drag the divider to resize panels; when focused, use the arrow keys for its direction</translation>
    </message>
    <message>
      <source>app.separation.bulk_selection</source>
      <translation>{count} channels selected</translation>
    </message>
    <message>
      <source>app.separation.bulk_role</source>
      <translation>Bulk channel role</translation>
    </message>
    <message>
      <source>app.separation.preview_channel</source>
      <translation>View channel</translation>
    </message>
    <message>
      <source>app.separation.display_window_visible</source>
      <translation>Per screen</translation>
    </message>
    <message>
      <source>app.separation.waveform_zoom</source>
      <translation>Waveform zoom</translation>
    </message>
    <message>
      <source>app.separation.play</source>
      <translation>Play</translation>
    </message>
    <message>
      <source>app.separation.pause</source>
      <translation>Pause</translation>
    </message>
    <message>
      <source>app.separation.restart</source>
      <translation>Back to start</translation>
    </message>
    <message>
      <source>app.separation.playback_position</source>
      <translation>Playback position {current} / {total}</translation>
    </message>
    <message>
      <source>app.separation.playback_help</source>
      <translation>Play the separated results without rerunning the analysis.</translation>
    </message>
    <message>
      <source>app.separation.cursor_time</source>
      <translation>Cursor {time} s</translation>
    </message>
    <message>
      <source>app.separation.playback_end</source>
      <translation>End of analysis interval reached</translation>
    </message>
    <message>
      <source>app.separation.browser_workspace</source>
      <translation>Waveform browser</translation>
    </message>
    <message>
      <source>app.separation.separation_workspace</source>
      <translation>EEG / EOG / EMG separation</translation>
    </message>
    <message>
      <source>app.separation.workspace_navigation</source>
      <translation>Workspace</translation>
    </message>
    <message>
      <source>app.separation.browser_workspace_help</source>
      <translation>Switch to waveform and spectrum browsing, retaining separation results. Load browser data through File.</translation>
    </message>
    <message>
      <source>app.separation.zoom_factor</source>
      <translation>{value}×</translation>
    </message>
    <message>
      <source>app.separation.display_window</source>
      <translation>Preview duration (keeps the analysis interval)</translation>
    </message>
    <message>
      <source>app.separation.preview_position</source>
      <translation>Preview position</translation>
    </message>
    <message>
      <source>app.separation.evidence_title</source>
      <translation>Component review</translation>
    </message>
    <message>
      <source>app.separation.component</source>
      <translation>Component</translation>
    </message>
    <message>
      <source>app.separation.source</source>
      <translation>Manual label</translation>
    </message>
    <message>
      <source>app.separation.group_0</source>
      <translation>EEG candidate</translation>
    </message>
    <message>
      <source>app.separation.group_1</source>
      <translation>Eye estimate</translation>
    </message>
    <message>
      <source>app.separation.group_2</source>
      <translation>Muscle contribution</translation>
    </message>
    <message>
      <source>app.separation.group_3</source>
      <translation>Unresolved</translation>
    </message>
    <message>
      <source>app.separation.undo</source>
      <translation>Undo last label</translation>
    </message>
    <message>
      <source>app.separation.clues_empty</source>
      <translation>After separation, select a component to inspect its clues.</translation>
    </message>
    <message>
      <source>app.separation.clues</source>
      <translation>Reference metrics
Eye reference correlation: {eye}
Muscle reference correlation: {muscle}
High-frequency power: {high}%
Assess with waveforms, spectra and experimental context.</translation>
    </message>
    <message>
      <source>app.separation.source_caption</source>
      <translation>Component amplitudes use arbitrary units. Numbering depends on the model; classification updates the preview.</translation>
    </message>
    <message>
      <source>app.separation.confirmed</source>
      <translation>Components reviewed</translation>
    </message>
    <message>
      <source>app.separation.confirmation_help</source>
      <translation>Confirmation enables export. Classification changes require confirmation again.</translation>
    </message>
    <message>
      <source>app.separation.cancel</source>
      <translation>Cancel task</translation>
    </message>
    <message>
      <source>app.separation.retry</source>
      <translation>Retry…</translation>
    </message>
    <message>
      <source>app.separation.start</source>
      <translation>Start separation</translation>
    </message>
    <message>
      <source>app.separation.export</source>
      <translation>Export results…</translation>
    </message>
    <message>
      <source>app.separation.next_busy</source>
      <translation>Processing. You may cancel; completed results are kept.</translation>
    </message>
    <message>
      <source>app.separation.next_open</source>
      <translation>Open a recording or try the teaching record.</translation>
    </message>
    <message>
      <source>app.separation.next_roles</source>
      <translation>Assign channel roles; select at least two observations.</translation>
    </message>
    <message>
      <source>app.separation.next_range</source>
      <translation>Choose 2–32 observations and a 5–120 s interval inside the recording.</translation>
    </message>
    <message>
      <source>app.separation.next_start</source>
      <translation>Ready to separate.</translation>
    </message>
    <message>
      <source>app.separation.next_review</source>
      <translation>Review the components, then confirm below to enable export.</translation>
    </message>
    <message>
      <source>app.separation.progress_inspecting</source>
      <translation>Inspecting recording, units and channels…</translation>
    </message>
    <message>
      <source>app.separation.progress_running</source>
      <translation>Reading the selected interval and separating…</translation>
    </message>
    <message>
      <source>app.separation.progress_exporting</source>
      <translation>Preparing export files…</translation>
    </message>
    <message>
      <source>app.separation.progress_publishing</source>
      <translation>Finishing the save. Please wait…</translation>
    </message>
    <message>
      <source>app.separation.setup_notice</source>
      <translation>Analysis settings are stored separately. Changing the input clears existing results. Source files remain read-only.</translation>
    </message>
    <message>
      <source>app.separation.review_notice</source>
      <translation>Initial labels are Unresolved. Groups reflect manual classification; source identification requires further evidence.</translation>
    </message>
    <message>
      <source>app.separation.exported</source>
      <translation>Exported to {path}</translation>
    </message>
    <message>
      <source>app.separation.error_generic</source>
      <translation>Operation incomplete ({code}). Check the inputs or choose a new save location and retry.</translation>
    </message>
    <message>
      <source>app.separation.analysis_trace</source>
      <translation>Analysis input · µV · includes mean</translation>
    </message>
    <message>
      <source>app.separation.component_trace</source>
      <translation>Selected component · arbitrary units</translation>
    </message>
    <message>
      <source>app.separation.spectrum</source>
      <translation>Full-interval power spectral density · arbitrary units²/Hz</translation>
    </message>
    <message>
      <source>app.separation.no_result</source>
      <translation>Waveforms appear after separation</translation>
    </message>
    <message>
      <source>app.separation.empty_group</source>
      <translation>No components</translation>
    </message>
    <message>
      <source>app.separation.export_title</source>
      <translation>Review export contents</translation>
    </message>
    <message>
      <source>app.separation.export_notice</source>
      <translation>Export seven CSV files and the analysis manifest to a new folder. Existing results are never overwritten.</translation>
    </message>
    <message>
      <source>app.separation.choose_export</source>
      <translation>Choose save location…</translation>
    </message>
    <message>
      <source>app.separation.export_parent</source>
      <translation>Choose parent folder</translation>
    </message>
    <message>
      <source>app.separation.new_directory</source>
      <translation>New results folder (enter a name that does not exist)</translation>
    </message>
    <message>
      <source>error.analysis.invalid_request</source>
      <translation>Check channel roles, analysis interval and sample rate, then retry.

field: {field}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.source_invalid</source>
      <translation>This recording cannot be used. Check its integrity, format, time axis and channel units.

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.unsupported_source</source>
      <translation>This recording format or layout is not supported for analysis. Choose a supported offline recording.

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.source_changed</source>
      <translation>The recording changed during analysis. Reopen it and separate again.

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.unknown_unit</source>
      <translation>Channel units are unknown. Add supported physical units to the source before analysis.

unit: {unit}</translation>
    </message>
    <message>
      <source>error.analysis.discontinuous_time</source>
      <translation>The interval contains time discontinuities. Choose a continuous interval and retry.

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.resource_limit</source>
      <translation>The selection exceeds processing limits. Shorten the interval, reduce observations or lower the output rate.

bytes: {bytes}, limit_bytes: {limit_bytes}</translation>
    </message>
    <message>
      <source>error.analysis.handle_not_found</source>
      <translation>The analysis recording is closed. Reopen it and retry.

handle: {handle}</translation>
    </message>
    <message>
      <source>error.analysis.export_failed</source>
      <translation>Saving failed. Check free space and folder permissions, then retry at a new location.

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.reconstruction_failed</source>
      <translation>Reconstruction validation failed. No results were exported. Analyze again and keep the source for investigation.

error_uV: {error_uV}</translation>
    </message>
    <message>
      <source>error.analysis.destination_exists</source>
      <translation>The destination exists. Choose a new results folder name that does not exist.

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.invalid_range</source>
      <translation>The interval is invalid. Choose a continuous 5–120 s interval inside the recording.</translation>
    </message>
    <message>
      <source>error.analysis.missing_context</source>
      <translation>The interval lacks filter context. Adjust its start time or shorten the interval.</translation>
    </message>
    <message>
      <source>error.analysis.input_too_large</source>
      <translation>The selection is too large. Shorten the interval or reduce observation channels.</translation>
    </message>
    <message>
      <source>error.analysis.flat_channel</source>
      <translation>An observation channel is flat. Exclude the channel and retry.</translation>
    </message>
    <message>
      <source>error.analysis.low_rank</source>
      <translation>Observations are too similar for stable separation. Remove duplicate channels or choose another interval.</translation>
    </message>
    <message>
      <source>error.analysis.not_converged</source>
      <translation>Separation did not converge. Choose another interval or adjust observations and retry.</translation>
    </message>
    <message>
      <source>error.analysis.non_finite</source>
      <translation>The recording contains non-finite values. Analysis stopped. Check the source data.</translation>
    </message>
    <message>
      <source>error.analysis.cancelled</source>
      <translation>Task cancelled. Adjust settings and retry when ready.</translation>
    </message>
    <message>
      <source>app.separation.no_reference</source>
      <translation>No reference provided</translation>
    </message>
    <message>
      <source>app.separation.open_teaching</source>
      <translation>Load Built-in Separation Example</translation>
    </message>
    <message>
      <source>app.separation.example_labels</source>
      <translation>Apply example labels</translation>
    </message>
    <message>
      <source>app.separation.teaching_notice</source>
      <translation>Synthetic teaching data; for practice only.</translation>
    </message>
    <message>
      <source>app.separation.unknown</source>
      <translation>Unknown</translation>
    </message>
    <message>
      <source>app.separation.hardware</source>
      <translation>Hardware reference: {reference}
Acquisition bandwidth: {lower} – {upper} Hz
Software cannot restore frequencies removed during acquisition.</translation>
    </message>
    <message>
      <source>error.analysis.adc_saturation</source>
      <translation>An observation saturated during acquisition. Choose an unclipped interval or exclude the affected channel and retry.

channel_id: {channel_id}, rail_samples: {rail_samples}, n_samples: {n_samples}</translation>
    </message>
    <message>
      <source>app.separation.export_files</source>
      <translation>original_uV.csv
analysis_uV.csv
eeg_uV.csv
eog_uV.csv
emg_uV.csv
unresolved_uV.csv
residual_uV.csv
analysis.json</translation>
    </message>
    <message>
      <source>app.separation.unit_title</source>
      <translation>Confirm CSV physical unit</translation>
    </message>
    <message>
      <source>app.separation.unit_required</source>
      <translation>CSV physical unit missing. Select the acquisition unit to continue; verify the source if unknown.</translation>
    </message>
    <message>
      <source>app.separation.next_rate</source>
      <translation>The output rate must not exceed the source rate. Choose 250 or 500 Hz. If the source is below 250 Hz, choose another recording.</translation>
    </message>
    <message>
      <source>app.separation.next_selected</source>
      <translation>Use at most 40 observation and reference channels in total. Exclude channels you do not need.</translation>
    </message>
    <message>
      <source>app.separation.evidence_details</source>
      <translation>Reference clues and help</translation>
    </message>
    <message>
      <source>app.capture.open</source>
      <translation>Open Device Recording Folder…</translation>
    </message>
    <message>
      <source>app.capture.view_recording</source>
      <translation>View recording</translation>
    </message>
    <message>
      <source>app.capture.stream</source>
      <translation>Stream</translation>
    </message>
    <message>
      <source>app.capture.stream_description</source>
      <translation>{name} · {rate} Hz · {channels} channels</translation>
    </message>
    <message>
      <source>app.capture.summary</source>
      <translation>Acquisition replay · {state} · gap records: {gaps}</translation>
    </message>
    <message>
      <source>app.capture.complete</source>
      <translation>Saved complete</translation>
    </message>
    <message>
      <source>app.capture.partial</source>
      <translation>Unconfirmed boundaries or gaps</translation>
    </message>
    <message>
      <source>app.capture.read_only_hint</source>
      <translation>Raw acquisition replay is currently read-only. Recorded units and gap information are preserved; processing and conversion are unavailable.</translation>
    </message>
    <message>
      <source>error.reader.capture_invalid</source>
      <translation>Cannot read the acquisition recording: {reason}</translation>
    </message>
    <message>
      <source>error.reader.capture_incomplete</source>
      <translation>Stop recording before opening it for replay.</translation>
    </message>
    <message>
      <source>error.reader.capture_missing_manifest</source>
      <translation>The companion manifest.json is missing. Open the complete acquisition recording folder.</translation>
    </message>
    <message>
      <source>error.reader.capture_empty</source>
      <translation>This recording contains no replayable samples.</translation>
    </message>
    <message>
      <source>error.reader.capture_corrupt_block</source>
      <translation>Recorded data failed checksum verification at sample {sample_index}.</translation>
    </message>
    <message>
      <source>error.reader.capture_slice_too_large</source>
      <translation>The requested playback window is too large. Choose a shorter time window.</translation>
    </message>
    <message>
      <source>app.device.title</source>
      <translation>Device acquisition</translation>
    </message>
    <message>
      <source>app.device.device_heading</source>
      <translation>Device</translation>
    </message>
    <message>
      <source>app.device.settings</source>
      <translation>Acquisition settings</translation>
    </message>
    <message>
      <source>app.device.sample_rate</source>
      <translation>Sample rate</translation>
    </message>
    <message>
      <source>app.device.apply</source>
      <translation>Apply settings</translation>
    </message>
    <message>
      <source>app.device.unsupported</source>
      <translation>USB and Bluetooth device adapters are not yet available.</translation>
    </message>
    <message>
      <source>app.device.connection_accessible</source>
      <translation>Connect or disconnect device</translation>
    </message>
    <message>
      <source>app.device.trace_accessible</source>
      <translation>Live signal traces</translation>
    </message>
    <message>
      <source>app.device.choose_directory</source>
      <translation>Choose a folder for the capture</translation>
    </message>
    <message>
      <source>app.device.simulator_connected</source>
      <translation>Simulated device · connected</translation>
    </message>
    <message>
      <source>app.device.simulator_disconnected</source>
      <translation>Try the simulated device</translation>
    </message>
    <message>
      <source>app.device.connecting</source>
      <translation>Working…</translation>
    </message>
    <message>
      <source>app.device.disconnect</source>
      <translation>Disconnect</translation>
    </message>
    <message>
      <source>app.device.connect_simulator</source>
      <translation>Connect simulator</translation>
    </message>
    <message>
      <source>app.device.stop_before_disconnect</source>
      <translation>Stop acquisition and recording before disconnecting.</translation>
    </message>
    <message>
      <source>app.device.settings_unapplied</source>
      <translation>Apply changed settings before starting.</translation>
    </message>
    <message>
      <source>app.device.simulated_notice</source>
      <translation>Simulated data with an estimated time base.</translation>
    </message>
    <message>
      <source>app.device.stopping</source>
      <translation>Stopping…</translation>
    </message>
    <message>
      <source>app.device.cancel_start</source>
      <translation>Cancel start</translation>
    </message>
    <message>
      <source>app.device.stop_and_save</source>
      <translation>Stop acquisition and save</translation>
    </message>
    <message>
      <source>app.device.stop</source>
      <translation>Stop acquisition</translation>
    </message>
    <message>
      <source>app.device.start</source>
      <translation>Start acquisition</translation>
    </message>
    <message>
      <source>app.device.connect_first</source>
      <translation>Connect the device first.</translation>
    </message>
    <message>
      <source>app.device.finalizing</source>
      <translation>Saving…</translation>
    </message>
    <message>
      <source>app.device.cancel_record</source>
      <translation>Cancel recording setup</translation>
    </message>
    <message>
      <source>app.device.stop_record</source>
      <translation>Stop recording</translation>
    </message>
    <message>
      <source>app.device.start_record</source>
      <translation>Start recording</translation>
    </message>
    <message>
      <source>app.device.start_first</source>
      <translation>Start acquisition first.</translation>
    </message>
    <message>
      <source>app.device.status_disconnected</source>
      <translation>Disconnected</translation>
    </message>
    <message>
      <source>app.device.status_starting</source>
      <translation>Starting acquisition</translation>
    </message>
    <message>
      <source>app.device.status_streaming</source>
      <translation>Acquiring · simulated</translation>
    </message>
    <message>
      <source>app.device.status_stopping</source>
      <translation>Stopping acquisition</translation>
    </message>
    <message>
      <source>app.device.status_idle</source>
      <translation>Connected · idle</translation>
    </message>
    <message>
      <source>app.device.status_faulted</source>
      <translation>Acquisition interrupted</translation>
    </message>
    <message>
      <source>app.device.gaps</source>
      <translation>Missing samples: {count}</translation>
    </message>
    <message>
      <source>app.device.gaps_unknown</source>
      <translation>Missing samples: {count}; some gaps have unknown length</translation>
    </message>
    <message>
      <source>app.device.signal_summary</source>
      <translation>{rate} Hz · {samples} samples · {gaps}</translation>
    </message>
    <message>
      <source>app.device.record_off</source>
      <translation>Recording not started</translation>
    </message>
    <message>
      <source>app.device.record_opening</source>
      <translation>Preparing recording…</translation>
    </message>
    <message>
      <source>app.device.record_active</source>
      <translation>Recording · written: {samples} samples · {path}</translation>
    </message>
    <message>
      <source>app.device.record_finalizing</source>
      <translation>Saving accepted samples…</translation>
    </message>
    <message>
      <source>app.device.record_saved</source>
      <translation>Recording saved · {path}</translation>
    </message>
    <message>
      <source>app.device.record_partial</source>
      <translation>Recording ended with incomplete data · {path}</translation>
    </message>
    <message>
      <source>app.device.record_failed</source>
      <translation>Recording stopped due to an error · {path}</translation>
    </message>
    <message>
      <source>app.device.return_live</source>
      <translation>Return to live</translation>
    </message>
    <message>
      <source>app.device.freeze</source>
      <translation>Freeze view</translation>
    </message>
    <message>
      <source>app.device.frozen_notice</source>
      <translation>View paused · acquisition continues</translation>
    </message>
    <message>
      <source>app.device.live_notice</source>
      <translation>Following live</translation>
    </message>
    <message>
      <source>app.device.global_warning</source>
      <translation>Device warning · return</translation>
    </message>
    <message>
      <source>app.device.global_recording</source>
      <translation>Recording · return</translation>
    </message>
    <message>
      <source>app.device.global_active</source>
      <translation>Acquisition active · return</translation>
    </message>
    <message>
      <source>app.device.exit_title</source>
      <translation>Active device task</translation>
    </message>
    <message>
      <source>app.device.exit_confirm</source>
      <translation>Finish device operations and save accepted recording data before exiting?</translation>
    </message>
    <message>
      <source>app.device.exit_failed_title</source>
      <translation>Could not stop and save</translation>
    </message>
    <message>
      <source>app.device.exit_failed</source>
      <translation>Device operations or recording did not finish normally. Saved data will be kept. Exit anyway?</translation>
    </message>
    <message>
      <source>app.device.error_detail</source>
      <translation>The operation failed. Check the device or save location and retry. Diagnostic code: {code}</translation>
    </message>
    <message>
      <source>app.device.unknown_unit</source>
      <translation>unit unknown</translation>
    </message>
    <message>
      <source>app.device.adaptive_scale</source>
      <translation>Each channel is auto-scaled independently; waveform heights cannot be compared.</translation>
    </message>
    <message>
      <source>app.device.channel_limit</source>
      <translation>Showing the first {shown} of {total} channels.</translation>
    </message>
    <message>
      <source>app.device.record_empty</source>
      <translation>Recording ended without samples · {path}</translation>
    </message>
    <message>
      <source>app.device.global_saving</source>
      <translation>Saving capture · return</translation>
    </message>
    <message>
      <source>app.device.source</source>
      <translation>Source</translation>
    </message>
    <message>
      <source>app.device.source_simulator</source>
      <translation>Local simulator</translation>
    </message>
    <message>
      <source>app.device.source_tcp</source>
      <translation>BFSP TCP</translation>
    </message>
    <message>
      <source>app.device.host</source>
      <translation>Host or IP address</translation>
    </message>
    <message>
      <source>app.device.port</source>
      <translation>Port</translation>
    </message>
    <message>
      <source>app.device.expected_identity</source>
      <translation>Expected device ID (optional)</translation>
    </message>
    <message>
      <source>app.device.tcp_plaintext</source>
      <translation>TCP is not encrypted; use a trusted network.</translation>
    </message>
    <message>
      <source>app.device.tcp_connected</source>
      <translation>TCP connected · {device}</translation>
    </message>
    <message>
      <source>app.device.tcp_disconnected</source>
      <translation>BFSP device or gateway</translation>
    </message>
    <message>
      <source>app.device.cancel_connection</source>
      <translation>Cancel connection</translation>
    </message>
    <message>
      <source>app.device.ble_title</source>
      <translation>BF4CH Bluetooth LE</translation>
    </message>
    <message>
      <source>app.device.ble_intro</source>
      <translation>EEG1, EEG2 and EMG bench tests at 500 SPS, gain 12×. Start manually after connecting.</translation>
    </message>
    <message>
      <source>app.device.ble_search</source>
      <translation>Search devices</translation>
    </message>
    <message>
      <source>app.device.ble_cancel</source>
      <translation>Stop search</translation>
    </message>
    <message>
      <source>app.device.ble_scanning</source>
      <translation>Searching for nearby BF4CH devices…</translation>
    </message>
    <message>
      <source>app.device.ble_empty</source>
      <translation>No BF4CH found. Check power and close other apps connected to the board.</translation>
    </message>
    <message>
      <source>app.device.ble_scan_error</source>
      <translation>Search failed. Check Bluetooth and permissions ({reason}).</translation>
    </message>
    <message>
      <source>app.device.ble_disconnect_first</source>
      <translation>Disconnect the current device before searching.</translation>
    </message>
    <message>
      <source>app.device.ble_connect</source>
      <translation>Connect</translation>
    </message>
    <message>
      <source>app.device.ble_mode</source>
      <translation>Select test mode</translation>
    </message>
    <message>
      <source>app.device.ble_short</source>
      <translation>Internal short</translation>
    </message>
    <message>
      <source>app.device.ble_square</source>
      <translation>Internal square wave</translation>
    </message>
    <message>
      <source>app.device.ble_start</source>
      <translation>Start test</translation>
    </message>
    <message>
      <source>app.device.ble_safety</source>
      <translation>Bench only. Leave H1 empty. No human or animal connections. Unplug USB, charger and programmer. Use an independent battery. AVDD cannot be verified automatically.</translation>
    </message>
    <message>
      <source>app.device.ble_confirm</source>
      <translation>Setup confirmed and C33 measured at 4.75–5.25 V during startup</translation>
    </message>
    <message>
      <source>app.device.ble_starting</source>
      <translation>Checking reference (8–16 s)</translation>
    </message>
    <message>
      <source>app.device.ble_streaming</source>
      <translation>Streaming · BLE</translation>
    </message>
    <message>
      <source>error.device.bf4ch_failed</source>
      <translation>BF4CH stopped ({reason}). Check v4 firmware, battery, USB and idle state.</translation>
    </message>
    <message>
      <source>error.device.bf4ch_unconfirmed</source>
      <translation>BF4CH stop not confirmed ({reason}). The board may still be sampling. Power it off.</translation>
    </message>
    <message>
      <source>app.device.connect_tcp</source>
      <translation>Connect TCP</translation>
    </message>
    <message>
      <source>app.device.tcp_settings_notice</source>
      <translation>TCP settings are determined by the device; editing is unavailable.</translation>
    </message>
    <message>
      <source>app.device.status_connecting</source>
      <translation>Connecting</translation>
    </message>
    <message>
      <source>app.device.status_streaming_tcp</source>
      <translation>Acquiring · TCP</translation>
    </message>
    <message>
      <source>app.device.tcp_settings_available</source>
      <translation>The device will validate the selected sample rate.</translation>
    </message>
    <message>
      <source>error.bfsp.invalid_frame</source>
      <translation>Device frames are damaged or discontinuous.</translation>
    </message>
    <message>
      <source>error.protocol.invalid_frame</source>
      <translation>Device frames are damaged or discontinuous.</translation>
    </message>
    <message>
      <source>error.protocol.sequence_gap</source>
      <translation>Device frames are damaged or discontinuous.</translation>
    </message>
    <message>
      <source>error.bfsp.invalid_payload</source>
      <translation>The device message does not match the protocol.</translation>
    </message>
    <message>
      <source>error.protocol.invalid_payload</source>
      <translation>The device message does not match the protocol.</translation>
    </message>
    <message>
      <source>error.bfsp.version_mismatch</source>
      <translation>The device protocol version is incompatible. Check both versions.</translation>
    </message>
    <message>
      <source>error.bfsp.limit_exceeded</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.protocol.limit_exceeded</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.capability.limit</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.acquisition.consumer_limit</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.acquisition.stream_limit</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.buffer.budget_exhausted</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.capture.backlog_overflow</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.recorder.queue_full</source>
      <translation>The configuration or buffer exceeds available capacity. Reduce the load and retry.</translation>
    </message>
    <message>
      <source>error.bfsp.timeout</source>
      <translation>The device response timed out. Check the operation state.</translation>
    </message>
    <message>
      <source>error.request.timeout</source>
      <translation>The device response timed out. Check the operation state.</translation>
    </message>
    <message>
      <source>error.bfsp.faulted</source>
      <translation>The device protocol connection stopped. Reconnect the device.</translation>
    </message>
    <message>
      <source>error.capability.unsupported</source>
      <translation>This feature is unavailable for this device or environment.</translation>
    </message>
    <message>
      <source>error.capture.unavailable</source>
      <translation>This feature is unavailable for this device or environment.</translation>
    </message>
    <message>
      <source>error.device.busy</source>
      <translation>The device is busy. Wait for its state to be confirmed.</translation>
    </message>
    <message>
      <source>error.device.invalid_state</source>
      <translation>The device is busy. Wait for its state to be confirmed.</translation>
    </message>
    <message>
      <source>error.device.config_conflict</source>
      <translation>The device configuration changed or is unsupported. Read and apply it again.</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_configuration</source>
      <translation>The device configuration changed or is unsupported. Read and apply it again.</translation>
    </message>
    <message>
      <source>error.device.invalid_endpoint</source>
      <translation>The connection address or port is invalid. Check the connection settings.</translation>
    </message>
    <message>
      <source>error.device.disconnected</source>
      <translation>The device disconnected. Check the device and reconnect.</translation>
    </message>
    <message>
      <source>error.device.identity_mismatch</source>
      <translation>The device data belongs to a different acquisition session.</translation>
    </message>
    <message>
      <source>error.acquisition.stale_block</source>
      <translation>The device data belongs to a different acquisition session.</translation>
    </message>
    <message>
      <source>error.acquisition.stale_capture</source>
      <translation>The device data belongs to a different acquisition session.</translation>
    </message>
    <message>
      <source>error.acquisition.stale_stream</source>
      <translation>The device data belongs to a different acquisition session.</translation>
    </message>
    <message>
      <source>error.acquisition.budget_mismatch</source>
      <translation>The device data belongs to a different acquisition session.</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_block</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_capture</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_descriptor</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_gap</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.overlap</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.counter_exhausted</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.buffer.allocation_failed</source>
      <translation>The acquisition data or descriptor is invalid. Check the device configuration.</translation>
    </message>
    <message>
      <source>error.acquisition.data_gap</source>
      <translation>Acquisition has a data gap. The missing interval is retained in the results.</translation>
    </message>
    <message>
      <source>error.acquisition.stream_end_missing</source>
      <translation>Acquisition has a data gap. The missing interval is retained in the results.</translation>
    </message>
    <message>
      <source>error.acquisition.no_data</source>
      <translation>The device started but no valid data arrived. Check its state.</translation>
    </message>
    <message>
      <source>error.clock.discontinuity</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.frequency_changed</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.invalid_parameters</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.negative_rtt</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.out_of_order</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.out_of_range</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.clock.overflow</source>
      <translation>The device time or synchronization measurement is discontinuous. Check the clock.</translation>
    </message>
    <message>
      <source>error.capture.session_not_found</source>
      <translation>The recording session is no longer valid. Start a new recording.</translation>
    </message>
    <message>
      <source>error.capture.disk_full</source>
      <translation>The disk is full and recording stopped. Check the data already saved.</translation>
    </message>
    <message>
      <source>error.capture.writer_failed</source>
      <translation>Recording failed to write. Check the output directory and saved data.</translation>
    </message>
    <message>
      <source>error.request.conflict</source>
      <translation>The operation ID conflicts with an existing request. Check the device state.</translation>
    </message>
    <message>
      <source>app.device.relative_time_notice</source>
      <translation>The sample-relative time axis does not establish clock synchronization.</translation>
    </message>
    <message>
      <source>app.device.signal_summary_multiple</source>
      <translation>Multiple streams · {samples} total samples · {gaps}</translation>
    </message>
    <message>
      <source>error.device.config_partial</source>
      <translation>The device configuration was only partly applied. Reconnect and read the actual configuration.</translation>
    </message>
    <message>
      <source>app.device.stop_before_configure</source>
      <translation>Stop acquisition before changing settings.</translation>
    </message>
    <message>
      <source>app.device.list_title</source>
      <translation>Device overview</translation>
    </message>
    <message>
      <source>app.device.list_intro</source>
      <translation>Add a connection or reconnect a saved device.</translation>
    </message>
    <message>
      <source>app.device.add_device</source>
      <translation>Add a device</translation>
    </message>
    <message>
      <source>app.device.rt_description</source>
      <translation>8 or 16 channels · Wi-Fi hotspot</translation>
    </message>
    <message>
      <source>app.device.select_connect</source>
      <translation>Set up connection</translation>
    </message>
    <message>
      <source>app.device.use_simulator</source>
      <translation>Use simulated device</translation>
    </message>
    <message>
      <source>app.device.use_tcp</source>
      <translation>BFSP TCP (advanced)</translation>
    </message>
    <message>
      <source>app.device.view_current</source>
      <translation>View current acquisition</translation>
    </message>
    <message>
      <source>app.device.recent_heading</source>
      <translation>Saved devices</translation>
    </message>
    <message>
      <source>app.device.recent_empty</source>
      <translation>No saved devices yet. A successful RT-BCI connection saves its settings here for next time.</translation>
    </message>
    <message>
      <source>app.device.recent_detail</source>
      <translation>RT-BCI · Wi-Fi · Last verified {date} · Not checked live</translation>
    </message>
    <message>
      <source>app.device.reconnect</source>
      <translation>Reconnect</translation>
    </message>
    <message>
      <source>app.device.back_to_list</source>
      <translation>Back to overview</translation>
    </message>
    <message>
      <source>app.device.profile_invalid</source>
      <translation>Some saved device records were ignored because they are invalid or unsupported.</translation>
    </message>
    <message>
      <source>app.device.profile_unavailable</source>
      <translation>Saved devices could not be read or saved. The existing file was preserved.</translation>
    </message>
    <message>
      <source>app.device.switch_blocked</source>
      <translation>Stop acquisition and finish recording before changing devices or Wi-Fi.</translation>
    </message>
    <message>
      <source>app.device.wifi_title</source>
      <translation>Connect RT-BCI</translation>
    </message>
    <message>
      <source>app.device.wifi_open_settings</source>
      <translation>Open Wi-Fi settings</translation>
    </message>
    <message>
      <source>app.device.wifi_retry</source>
      <translation>Retry detection</translation>
    </message>
    <message>
      <source>app.device.wifi_advanced</source>
      <translation>Advanced settings</translation>
    </message>
    <message>
      <source>app.device.wifi_name</source>
      <translation>Device name</translation>
    </message>
    <message>
      <source>app.device.wifi_channels</source>
      <translation>Force channel count (only if detection fails)</translation>
    </message>
    <message>
      <source>app.device.wifi_choose_channels</source>
      <translation>Auto</translation>
    </message>
    <message>
      <source>app.device.wifi_host</source>
      <translation>Device address</translation>
    </message>
    <message>
      <source>app.device.wifi_http_port</source>
      <translation>Device HTTP port</translation>
    </message>
    <message>
      <source>app.device.wifi_listen_port</source>
      <translation>Computer data listening port</translation>
    </message>
    <message>
      <source>app.device.wifi_local</source>
      <translation>Computer address for device callback</translation>
    </message>
    <message>
      <source>app.device.wifi_auto</source>
      <translation>Automatic</translation>
    </message>
    <message>
      <source>app.device.wifi_gain</source>
      <translation>Declared gain</translation>
    </message>
    <message>
      <source>app.device.wifi_raw_count</source>
      <translation>Raw counts (unconfirmed)</translation>
    </message>
    <message>
      <source>app.device.wifi_reference</source>
      <translation>Declared reference voltage</translation>
    </message>
    <message>
      <source>app.device.wifi_response</source>
      <translation>Device responded</translation>
    </message>
    <message>
      <source>app.device.wifi_probing</source>
      <translation>Checking for device…</translation>
    </message>
    <message>
      <source>app.device.wifi_waiting</source>
      <translation>Device not yet detected</translation>
    </message>
    <message>
      <source>app.device.wifi_response_detail</source>
      <translation>Device responded. Confirm the channel count and connect.</translation>
    </message>
    <message>
      <source>app.device.wifi_hotspot_help</source>
      <translation>Connect to the device hotspot in system Wi-Fi settings (for example OpenBCI-RYTY). Detection resumes automatically. Internet access is not required.</translation>
    </message>
    <message>
      <source>app.device.wifi_route_detected</source>
      <translation>Detected local route: {address}</translation>
    </message>
    <message>
      <source>app.device.wifi_raw_gain</source>
      <translation>Gain is unconfirmed; display and recording use raw counts.</translation>
    </message>
    <message>
      <source>app.device.wifi_declared_gain</source>
      <translation>Gain and reference voltage are user-declared, not hardware-verified.</translation>
    </message>
    <message>
      <source>app.device.wifi_settings_failed</source>
      <translation>Could not open system Wi-Fi settings. Connect to the device hotspot using your system settings.</translation>
    </message>
    <message>
      <source>app.device.wifi_connect</source>
      <translation>Connect and view waveform</translation>
    </message>
    <message>
      <source>app.device.wifi_connected</source>
      <translation>RT-BCI · connected</translation>
    </message>
    <message>
      <source>app.device.wifi_disconnected</source>
      <translation>RT-BCI · disconnected</translation>
    </message>
    <message>
      <source>app.device.wifi_config_unverified</source>
      <translation>Device configuration has not been verified; selected settings are requests.</translation>
    </message>
    <message>
      <source>app.device.wifi_requested</source>
      <translation>Requested rate: {rate} Hz</translation>
    </message>
    <message>
      <source>app.device.status_streaming_wifi</source>
      <translation>Acquiring from RT-BCI</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_probing</source>
      <translation>Checking device…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_stopping</source>
      <translation>Stopping previous device stream…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_listening</source>
      <translation>Opening data listener…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_waiting</source>
      <translation>Waiting for device data connection…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_configuring</source>
      <translation>Applying requested settings…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_ready</source>
      <translation>Device ready</translation>
    </message>
    <message>
      <source>app.device.rt_name</source>
      <translation>RT-BCI</translation>
    </message>
    <message>
      <source>error.device.rt_bci_http</source>
      <translation>The device request failed. Check power, Wi-Fi and the device address, then retry.</translation>
    </message>
    <message>
      <source>error.device.rt_bci_incompatible</source>
      <translation>The response is not from a compatible RT-BCI device. Check the address and device.</translation>
    </message>
    <message>
      <source>error.device.rt_bci_callback</source>
      <translation>The device data connection could not be established. Check the local address and listening port.</translation>
    </message>
    <message>
      <source>error.device.rt_bci_invalid_data</source>
      <translation>The device data stream is invalid or did not finish as expected. Check the device and reconnect.</translation>
    </message>
    <message>
      <source>app.device.manager_title</source>
      <translation>Device connection center</translation>
    </message>
    <message>
      <source>app.device.manager_intro</source>
      <translation>Connecting automatically opens the device waveform.</translation>
    </message>
    <message>
      <source>app.device.manager_navigation</source>
      <translation>Connections</translation>
    </message>
    <message>
      <source>app.device.manager_single</source>
      <translation>One device at a time. Saved devices are checked again before connecting.</translation>
    </message>
    <message>
      <source>app.device.manager_overview</source>
      <translation>Overview</translation>
    </message>
    <message>
      <source>app.device.manager_current</source>
      <translation>Current device: {device}</translation>
    </message>
    <message>
      <source>app.device.manager_no_connection</source>
      <translation>Choose a device to connect.</translation>
    </message>
    <message>
      <source>app.device.manager_tcp_title</source>
      <translation>BFSP TCP connection</translation>
    </message>
    <message>
      <source>app.device.manager_tcp_intro</source>
      <translation>Enter the address of a BFSP device. For RT-BCI, use its dedicated connection on the left.</translation>
    </message>
    <message>
      <source>app.device.manager_simulator_intro</source>
      <translation>Try connections, live traces and raw recording without hardware. This source generates simulated signals.</translation>
    </message>
    <message>
      <source>app.device.manager_wifi_network</source>
      <translation>1 · Join the device network</translation>
    </message>
    <message>
      <source>app.device.manager_wifi_parameters</source>
      <translation>2 · Confirm acquisition settings</translation>
    </message>
    <message>
      <source>app.device.next_network</source>
      <translation>Join the device hotspot to check its response automatically.</translation>
    </message>
    <message>
      <source>app.device.next_connect</source>
      <translation>The waveform starts automatically. Start recording separately.</translation>
    </message>
    <message>
      <source>app.device.remove_profile</source>
      <translation>Remove</translation>
    </message>
    <message>
      <source>app.device.remove_profile_help</source>
      <translation>Remove this saved entry. The current connection and acquisition continue.</translation>
    </message>
    <message>
      <source>app.device.connections</source>
      <translation>Connect device</translation>
    </message>
    <message>
      <source>app.device.file_waveform</source>
      <translation>File waveform</translation>
    </message>
    <message>
      <source>app.device.signal_amplitude</source>
      <translation>Amplitude (per-channel units)</translation>
    </message>
    <message>
      <source>app.device.view_help</source>
      <translation>Controls</translation>
    </message>
    <message>
      <source>app.device.view_window</source>
      <translation>Time window</translation>
    </message>
    <message>
      <source>app.device.view_seconds</source>
      <translation>{seconds} s</translation>
    </message>
    <message>
      <source>app.device.view_channels</source>
      <translation>Channels</translation>
    </message>
    <message>
      <source>app.device.view_all_channels</source>
      <translation>All channels</translation>
    </message>
    <message>
      <source>app.device.view_only_hint</source>
      <translation>Display only; raw samples and recording are unchanged.
Ctrl + wheel: time zoom. Shift + wheel: amplitude zoom. Wheel: scroll channels.
Click the waveform, then Space: pause/live; +/−: time zoom; 0 or double-click: reset.
While paused, drag or use Left/Right to inspect the cached window.</translation>
    </message>
    <message>
      <source>app.device.view_paused</source>
      <translation>View paused</translation>
    </message>
    <message>
      <source>app.device.view_waiting</source>
      <translation>Waiting for data</translation>
    </message>
    <message>
      <source>app.device.view_stopped</source>
      <translation>Stopped · last waveform</translation>
    </message>
    <message>
      <source>app.device.view_reset</source>
      <translation>Reset view</translation>
    </message>
    <message>
      <source>app.device.view_gain</source>
      <translation>Amplitude ×{gain}</translation>
    </message>
    <message>
      <source>app.device.live_advanced</source>
      <translation>Acquisition settings</translation>
    </message>
    <message>
      <source>app.device.connection_advanced</source>
      <translation>Advanced connections</translation>
    </message>
    <message>
      <source>app.device.status_streaming_live</source>
      <translation>Receiving device signals</translation>
    </message>
    <message>
      <source>app.device.status_connection_failed</source>
      <translation>Connection failed</translation>
    </message>
    <message>
      <source>app.device.status_start_failed</source>
      <translation>Could not start acquisition</translation>
    </message>
    <message>
      <source>app.device.copy_diagnostics</source>
      <translation>Copy diagnostics</translation>
    </message>
    <message>
      <source>app.device.request_detail</source>
      <translation>{method} {path}: {result}</translation>
    </message>
    <message>
      <source>app.device.request_timeout</source>
      <translation>Request timed out</translation>
    </message>
    <message>
      <source>app.device.request_rejected</source>
      <translation>Device rejected the request</translation>
    </message>
    <message>
      <source>app.device.request_transport</source>
      <translation>Network connection failed</translation>
    </message>
    <message>
      <source>app.device.callback_detail</source>
      <translation>The device must connect back to {address}:{port}. Allow this test app to receive inbound connections through Windows Firewall and check the selected network interface.</translation>
    </message>
    <message>
      <source>app.device.response_detail</source>
      <translation>Device rejection: {detail}</translation>
    </message>
    <message>
      <source>app.device.open_logs</source>
      <translation>Open logs</translation>
    </message>
    <message>
      <source>app.device.logs_unavailable</source>
      <translation>Could not open acquisition log location: {path}</translation>
    </message>
    <message><source>app.signal.offline_mode</source><translation>Segment filtering</translation></message>
    <message><source>app.signal.causal_mode</source><translation>Continuous filtering</translation></message>
    <message><source>app.signal.execution_mode</source><translation>Filtering method</translation></message>
    <message><source>app.signal.offline_mode_hint</source><translation>For reviewing files: zero-phase filtering processes the current segment; its edges may be affected.</translation></message>
    <message><source>app.signal.causal_mode_hint</source><translation>For live acquisition: causal filtering processes new samples continuously and may shift signal timing.</translation></message>
    <message><source>app.signal.live_tools</source><translation>Live signal · processing and analysis use full samples</translation></message>
    <message><source>app.signal.shared_tools</source><translation>Processing, display and analysis share the signal window. Raw recording remains independent.</translation></message>
    <message><source>app.signal.continuous_segment</source><translation>Using the longest valid continuous segment in this window.</translation></message>
    <message><source>app.signal.amplitude_unit</source><translation>Amplitude ({unit})</translation></message>
    <message><source>app.signal.power_unit</source><translation>Band power ({unit}²)</translation></message>
    <message><source>app.signal.psd_unit</source><translation>PSD ({unit}²/Hz)</translation></message>
    <message><source>app.signal.db_unit</source><translation>PSD (dB re 1 {unit}²/Hz)</translation></message>
    <message><source>error.signal.no_samples</source><translation>Waiting for valid samples.</translation></message>
    <message><source>error.signal.window_too_large</source><translation>This signal window is too large. Shorten the window or select fewer channels.</translation></message>
    <message><source>error.signal.incompatible_units</source><translation>Re-referencing requires compatible channel units. Use the original reference or select a stream with matching units.</translation></message>
    <message><source>error.signal.invalid_window</source><translation>This signal window cannot be processed as full samples.</translation></message>
    <message><source>error.signal.insufficient_continuous_data</source><translation>Not enough continuous samples. Widen the window or select another segment.</translation></message>
    <message><source>app.signal.separate_selection</source><translation>Separate selected segment</translation></message>
    <message><source>app.separation.selection_source</source><translation>Current signal selection</translation></message>
    <message><source>app.separation.selection_hint</source><translation>An independent analysis snapshot of this selection. Original data remains unchanged.</translation></message>
    <message><source>app.signal.window</source><translation>{format} | {t0}-{t1} s | +/-{amplitude} {unit} | {n_visible} visible channels</translation></message>
    <message><source>app.signal.color_range</source><translation>{min}–{max} dB re 1 {unit}²/Hz</translation></message>
    <message><source>error.signal.invalid_filter_parameters</source><translation>Filter frequencies must be positive and below half the current sampling rate. The low cutoff must be below the high cutoff.</translation></message>
    <message><source>app.separation.device_snapshot</source><translation>Get device segment</translation></message>
    <message><source>app.separation.device_snapshot_help</source><translation>Capture up to the latest 10 seconds of continuous raw samples from the selected stream; at least 5 seconds are required. A new segment replaces results and labels, retaining channel roles for the same stream. Acquisition and recording continue.</translation></message>
    <message><source>app.separation.connect_device</source><translation>Connect device…</translation></message>
    <message><source>app.separation.device_stream</source><translation>Device stream</translation></message>
    <message><source>app.separation.device_available</source><translation>Device available for capture: {device}</translation></message>
    <message><source>app.separation.device_unavailable</source><translation>Manage connections from the Device menu.</translation></message>
    <message><source>app.separation.progress_snapshot</source><translation>Getting analysis segment…</translation></message>
    <message><source>app.separation.simulated_source</source><translation>Simulated: {device}</translation></message>
    <message><source>app.separation.snapshot_interval</source><translation>Source {start}–{end} s · {unit} · float32 input snapshot</translation></message>
    <message><source>app.separation.next_choose_input</source><translation>Open a file or get a device segment.</translation></message>
      <message><source>app.separation.live_start</source><translation>Start live ICA</translation></message>
    <message><source>app.separation.live_stop</source><translation>Stop live display</translation></message>
    <message><source>app.separation.live_help</source><translation>Apply the reviewed, fixed ICA model to new raw samples from the same device. Use 250 or 500 Hz with a matching model output rate and notch off.</translation></message>
    <message><source>app.separation.live_connect</source><translation>Connect a device, then capture a segment to fit ICA.</translation></message>
    <message><source>app.separation.live_prepare</source><translation>Capture device segment → set observation channels → start separation.</translation></message>
    <message><source>app.separation.live_incompatible</source><translation>Refit from the current device at 250 or 500 Hz, with a matching output rate and notch off.</translation></message>
    <message><source>app.separation.live_review</source><translation>Review and label components, confirm the review, then start live display.</translation></message>
    <message><source>app.separation.live_ready</source><translation>Model ready to process incoming samples.</translation></message>
    <message><source>app.separation.live_running</source><translation>Live · updated to {seconds} s · fixed model</translation></message>
    <message><source>app.separation.live_gaps</source><translation>Live · updated to {seconds} s · gaps preserved</translation></message>
    <message><source>app.separation.live_collecting</source><translation>Waiting for continuous samples: {seconds} / 5.0 s. Acquisition and recording continue; cancel anytime.</translation></message>
    <message><source>app.separation.live_scores</source><translation>Live traces use the fixed model. Stop live display to inspect scores and clues from the calibration segment.</translation></message>
    <message><source>app.separation.all_observations</source><translation>Use all as observations</translation></message>
    <message><source>app.separation.all_observations_help</source><translation>Use only when every channel is a valid mixed signal; adjust bad channels and reference channels individually.</translation></message>
    <message><source>app.separation.live_analysis_trace</source><translation>Input (calibration mean removed)</translation></message>
    <message><source>app.separation.live_spectrum</source><translation>Current continuous segment PSD · arbitrary units²/Hz</translation></message>
    <message><source>app.separation.workflow_step_1</source><translation>1. Prepare signal</translation></message>
    <message><source>app.separation.workflow_step_2</source><translation>2. Fit model</translation></message>
    <message><source>app.separation.workflow_step_3</source><translation>3. Review components</translation></message>
    <message><source>app.separation.workflow_step_4</source><translation>4. View results</translation></message>
    <message><source>app.separation.prepare_calibration</source><translation>Capture calibration segment</translation></message>
    <message><source>app.separation.retake_calibration</source><translation>Recapture calibration segment</translation></message>
    <message><source>app.separation.fit_model</source><translation>Fit separation model</translation></message>
    <message><source>app.separation.workflow_empty</source><translation>Connect from Device, or use File to open a data file or load the built-in separation example.</translation></message>
    <message><source>app.separation.workflow_prepare</source><translation>Use the connected device to capture at least 5 seconds of continuous calibration data.</translation></message>
    <message><source>app.separation.workflow_wait</source><translation>Preparing calibration data. Acquisition and raw recording continue.</translation></message>
    <message><source>app.separation.workflow_review</source><translation>Review components on the right, label EEG, EOG, EMG or unresolved, then confirm the review.</translation></message>
    <message><source>app.separation.workflow_live</source><translation>Review complete: start live ICA for incoming samples, or export the calibration segment.</translation></message>
    <message><source>app.separation.workflow_fit</source><translation>Channels and interval are ready. Fit the separation model.</translation></message>
    <message><source>app.separation.active_input</source><translation>Current analysis input</translation></message>
    <message><source>app.separation.help_open</source><translation>Instructions</translation></message>
    <message><source>app.separation.role_help_open</source><translation>Channel role guide</translation></message>
    <message><source>app.separation.metadata_open</source><translation>Acquisition info…</translation></message>
    <message><source>app.separation.shortcuts_open</source><translation>Plot controls</translation></message>
    <message><source>app.separation.help_close</source><translation>Close</translation></message>
    <message><source>app.separation.help_title</source><translation>Separation guide and acquisition information</translation></message>
    <message><source>app.separation.help_tab_0</source><translation>Workflow</translation></message>
    <message><source>app.separation.help_tab_1</source><translation>Channel roles</translation></message>
    <message><source>app.separation.help_tab_2</source><translation>Plot controls</translation></message>
    <message><source>app.separation.help_tab_3</source><translation>Acquisition info</translation></message>
    <message><source>app.separation.guide_steps</source><translation>1. Prepare a signal
Connect through Device, or load data from File. Assign channel roles, with at least two channels participating.

2. Build a model
Set the analysis interval and start separation. The built-in example provides preset parameters.

3. Review components
Classify ICs using waveforms, spectra and reference clues.

4. View results
Check Reviewed components to confirm the grouping and enable export. Device processing also requires Start continuous ICA.

Continuous mode requires matching device/model sample rates of 250 or 500 Hz, with notch off.</translation></message>
    <message><source>app.separation.roles_intro</source><translation>Assign at least two channels to ICA fitting. Reference channels support component classification.</translation></message>
    <message><source>app.separation.view_shortcuts</source><translation>Focus the grouped waveform to use shortcuts.

Ctrl + wheel: time zoom around the pointer
Shift + wheel: amplitude zoom
+ / −: time zoom
↑ / ↓: amplitude zoom
← / → or left drag: pan an offline or paused window
0 or double-click: reset to 10 s and 1×
Space: play/pause offline results or pause/resume live viewing

Live viewing follows the latest signal. Pausing holds the display while acquisition, processing and raw recording continue. Resume returns to the latest frame. The analysis interval is set on the left.</translation></message>
    <message><source>app.separation.window_value</source><translation>{seconds} s</translation></message>
    <message><source>app.separation.acquisition_summary</source><translation>Input: {source}
Sample rate: {rate} Hz
Channels: {channels}
Duration: {seconds} s
Unit: {unit}</translation></message>
    <message><source>app.separation.role_help_0</source><translation>Assign a channel role before fitting.</translation></message>
    <message><source>app.separation.role_help_1</source><translation>Observation channel for ICA fitting. May contain mixed brain, eye and muscle signals.</translation></message>
    <message><source>app.separation.role_help_2</source><translation>Eye-activity reference for component classification; excluded from ICA fitting.</translation></message>
    <message><source>app.separation.role_help_3</source><translation>Muscle-activity reference for component classification; excluded from ICA fitting.</translation></message>
    <message><source>app.separation.role_help_4</source><translation>Omit this channel from analysis. Use for disconnected, saturated or poor-contact channels.</translation></message>
    <message><source>app.separation.view_hint</source><translation>Ctrl + wheel: time zoom; Shift + wheel: amplitude zoom. Full shortcuts: Instructions → Plot controls.</translation></message>
    <message><source>app.separation.view_pause</source><translation>Pause view</translation></message>
    <message><source>app.separation.view_resume</source><translation>Resume view</translation></message>
    <message><source>app.separation.view_wait</source><translation>Separation result not ready</translation></message>
    <message><source>app.separation.view_frozen</source><translation>Continuous ICA · view paused at {seconds} s</translation></message>
    <message><source>app.separation.view_offline_playing</source><translation>Offline result · playing</translation></message>
    <message><source>app.separation.view_offline_paused</source><translation>Offline result · paused</translation></message>
    <message><source>app.separation.help_tab_4</source><translation>Component review</translation></message>
    <message><source>app.separation.review_hint</source><translation>Select an IC, then choose its category.</translation></message>
    <message><source>app.separation.review_empty</source><translation>Component review becomes available after model fitting.</translation></message>
    <message><source>app.separation.review_confirm_hint</source><translation>Confirm the review to enter step 4. Unresolved components may be retained.</translation></message>
    <message><source>app.separation.review_steps</source><translation>Component review
IC denotes an independent component. Amplitudes use arbitrary units.
Select an IC to inspect its waveform and spectrum. Reference correlations and the high-frequency ratio provide supporting evidence.</translation></message>
    <message><source>app.separation.group_help_0</source><translation>A brain-activity candidate identified through manual review.</translation></message>
    <message><source>app.separation.group_help_1</source><translation>A component associated with eye activity or an eye reference.</translation></message>
    <message><source>app.separation.group_help_2</source><translation>A component associated with muscle activity or a muscle reference.</translation></message>
    <message><source>app.separation.group_help_3</source><translation>Source undetermined. The signal remains in the Unresolved group.</translation></message>
    <message><source>app.separation.review_finish</source><translation>Grouped results
Classification updates the grouped waveforms. Empty groups display No components. View channel selects the observation channel for projection. Undo last label restores the previous classification.

Confirmation
Check Reviewed components to enter step 4 and enable export. Classification changes require confirmation again. Group labels express a manual assessment of source.

Continuous processing
Compatible device models support continuous ICA. Export covers the model-building segment.

Practice
The built-in separation example includes teaching labels. The simulator supports workflow testing.</translation></message>
    <message><source>app.separation.component_classification</source><translation>Classification for IC {component}</translation></message>
    <message><source>app.separation.component_trace_selected</source><translation>IC {component} · arbitrary units</translation></message>
    <message><source>app.device.simulator_profile</source><translation>Simulation signal</translation></message>
    <message><source>app.device.simulator_ica</source><translation>ICA mixture</translation></message>
    <message><source>app.device.simulator_periodic</source><translation>Periodic waves</translation></message>
    <message><source>app.device.simulator_ica_hint</source><translation>Three mixtures with eye and muscle reference channels.</translation></message>
    <message><source>app.device.simulator_periodic_hint</source><translation>Four periodic channels for acquisition and spectrum tests.</translation></message>
    <message><source>app.separation.simulator_notice</source><translation>Synthetic ICA signal: 3 mixtures, eye and muscle references.</translation></message>
    <message><source>app.separation.selected_component</source><translation>IC {component} / {count}</translation></message>
    <message><source>app.separation.select_component</source><translation>Select an IC</translation></message>
    <message><source>app.separation.previous_component</source><translation>Previous</translation></message>
    <message><source>app.separation.next_component</source><translation>Next</translation></message>
    <message><source>app.separation.input_channel_trace</source><translation>Input · {channel} · {unit} · including mean</translation></message>
    <message><source>app.separation.live_input_channel_trace</source><translation>Input (model mean removed) · {channel} · {unit}</translation></message>
    <message><source>app.separation.group_channel_trace</source><translation>{group} · {channel} · {components} · {unit}</translation></message>
    <message><source>app.separation.component_view_0</source><translation>IC waveform</translation></message>
    <message><source>app.separation.component_view_1</source><translation>Spectrum</translation></message>
    <message><source>app.separation.component_view_2</source><translation>Reference</translation></message>
    <message><source>app.separation.undo_compact</source><translation>Undo label</translation></message>
    <message><source>app.separation.example_labels_compact</source><translation>Apply example labels</translation></message>
    <message><source>app.separation.component_contribution</source><translation>{components} contribution</translation></message>
    <message><source>app.separation.axis_time</source><translation>Time (s)</translation></message>
    <message><source>app.separation.axis_frequency</source><translation>Frequency (Hz)</translation></message>
    <message><source>app.separation.axis_amplitude</source><translation>Amplitude ({unit})</translation></message>
    <message><source>app.separation.axis_psd</source><translation>PSD (a.u.²/Hz)</translation></message>
    <message><source>app.separation.component_plot_controls</source><translation>Ctrl+wheel: zoom time. Shift+wheel: zoom IC amplitude. Drag: pan. Double-click or 0: reset. a.u. denotes arbitrary units.</translation></message>
    <message><source>app.browser.view_hint</source><translation>Display only; original samples and exported data are unchanged.
Ctrl+wheel: zoom time around the pointer. Shift+wheel: zoom amplitude. Wheel: scroll channels.
Click the waveform, then Space: play/pause; +/−: zoom time; 0 or double-click: restore a 10-second window and 1× amplitude.
When playback is paused and annotation mode is off, drag or use Left/Right to browse the file.</translation></message>
    <message><source>app.separation.feedback_error</source><translation>Error: {message}</translation></message>
    <message><source>app.separation.feedback_warning</source><translation>Warning: {message}</translation></message>
    <message><source>app.separation.next_observations</source><translation>Select 2–32 observation channels for separation. Reference channels do not count as observations.</translation></message>
    <message><source>app.device.detecting_channels</source><translation>Detecting channels…</translation></message>
    <message><source>app.device.channel_count</source><translation>{count} channels</translation></message>
    <message><source>app.device.wifi_power_notice</source><translation>For 16 channels, connect the expansion board before power-up. The count is set at power-up; power off and restart after changing the board.</translation></message>
    <message><source>error.device.rt_bci_unrecognized_stream</source><translation>Cannot recognize the data stream. Check the device, or force the channel count in Advanced and retry.</translation></message>
    <message><source>error.device.channel_count_adjusted</source><translation>Detected channel count differs from the forced value. Using the detected count.</translation></message>
    <message><source>app.browser.display_channels</source><translation>Waveform channel visibility</translation></message>
    <message><source>app.processing.global_reference</source><translation>Global rereferencing</translation></message>
    <message><source>app.processing.filter_scope</source><translation>Filter scope</translation></message>
    <message><source>app.processing.global_filter_scope_hint</source><translation>Apply this row’s filters to every channel. Clear the checkbox to restore individual channel settings.</translation></message>
    <message><source>app.processing.all_channels</source><translation>All channels</translation></message>
    <message><source>app.processing.checked_channels</source><translation>Checked channels only</translation></message>
    <message><source>app.processing.scoped_bandpass</source><translation>Bandpass filter</translation></message>
    <message><source>app.processing.checked_scope_summary</source><translation>Filter scope: {count} checked channels</translation></message>
    <message><source>app.processing.highpass</source><translation>High-pass</translation></message>
  <message><source>app.processing.lowpass</source><translation>Low-pass</translation></message>
  <message><source>app.processing.channel_notch</source><translation>Notch</translation></message>
  <message><source>app.processing.max_multiple</source><translation>Max. multiple</translation></message>
  <message><source>app.processing.channel_invalid</source><translation>Frequencies must be below {nyquist} Hz. When both cutoffs are enabled, high-pass must be below low-pass.</translation></message>
  <message><source>app.processing.return_panel</source><translation>Return to dock</translation></message>
  <message><source>app.resource.cpu</source><translation>CPU</translation></message>
  <message><source>app.resource.memory</source><translation>Memory</translation></message>
  <message><source>app.resource.system_usage</source><translation>System CPU and physical memory usage. Updates once per second.</translation></message>
</context>
</TS>
