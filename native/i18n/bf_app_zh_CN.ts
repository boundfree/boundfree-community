<?xml version="1.0" encoding="utf-8"?>
<TS version="2.1" language="zh_CN">
  <context>
    <name>app</name>
    <message>
      <source>app.window_title</source>
      <translation>{product_name} {version}</translation>
    </message>
    <message>
      <source>app.main.empty_state</source>
      <translation>未打开文件</translation>
    </message>
    <message>
      <source>app.menu.file</source>
      <translation>文件</translation>
    </message>
    <message>
      <source>app.menu.language</source>
      <translation>语言</translation>
    </message>
    <message>
      <source>app.menu.view</source>
      <translation>视图</translation>
    </message>
    <message>
      <source>app.menu.device</source>
      <translation>设备</translation>
    </message>
    <message>
      <source>app.menu.theme</source>
      <translation>主题</translation>
    </message>
    <message><source>app.menu.tools</source><translation>工具</translation></message>
    <message><source>app.sleep.title</source><translation>睡眠分析</translation></message>
    <message><source>app.pro.locked_feature</source><translation>{feature}（Pro 解锁）</translation></message>
    <message><source>app.menu.help</source><translation>帮助</translation></message>
    <message><source>app.help.guide</source><translation>功能指南</translation></message>
    <message><source>app.help.about</source><translation>关于与联系</translation></message>
    <message><source>app.help.close</source><translation>关闭</translation></message>
    <message><source>app.help.version</source><translation>软件版本 {version}</translation></message>
    <message><source>app.help.description</source><translation>BoundFree-EEG/ECoG 是面向科研的头皮脑电（EEG）和皮层脑电（ECoG）采集和分析软件，支持实时查看、文件回放、信号处理、标注和同步视频。</translation></message>
    <message><source>app.help.support</source><translation>联系与支持</translation></message>
    <message><source>app.help.email</source><translation>技术支持与授权咨询</translation></message>
    <message><source>app.help.feedback</source><translation>在项目反馈页报告问题</translation></message>
    <message><source>app.help.feedback_hint</source><translation>反馈时请附上软件版本和复现步骤。请勿在公开问题中上传原始脑电、受试者信息或许可证。</translation></message>
    <message><source>app.help.topic.files</source><translation>文件与回放</translation></message>
    <message><source>app.help.body.files</source><translation>从「文件」打开脑电数据文件或设备录制文件夹。打开包含多路数据流的录制后，可选择需要查看的数据流。&#10;使用波形下方的播放、倍速和进度控件回放。暂停时可拖动波形查看前后片段。</translation></message>
    <message><source>app.help.topic.waveform</source><translation>波形浏览</translation></message>
    <message><source>app.help.body.waveform</source><translation>在波形上方调整时间窗和幅值。勾选「自动幅值」可让显示随信号调整。&#10;在波形区域，Ctrl＋滚轮缩放时间，Shift＋滚轮调节显示幅值，普通滚轮浏览通道。这些显示操作不会改动原始数据。</translation></message>
    <message><source>app.help.topic.channels</source><translation>通道与滤波</translation></message>
    <message><source>app.help.body.channels</source><translation>在「通道」面板勾选需要显示的通道。每行可独立设置低通、高通及陷波的频率和开关。陷波最高可设为基频的 50 倍，只应用低于奈奎斯特频率的谐波。&#10;「工具 → 波形预览设置」用于选择原始或处理后的显示来源、参考方式及处理模式。基础版支持滤波预览。</translation></message>
    <message><source>app.help.topic.analysis</source><translation>频谱与相干性</translation></message>
    <message><source>app.help.body.analysis</source><translation>「分析」面板使用当前波形时间窗和预览数据。功率谱密度用于查看功率在频率上的分布，也可切换至 FFT 幅值谱。STFT 时频图用于观察频率成分随时间的变化。&#10;相干性用于比较两通道在不同频率上的关联程度。在相应页签选择通道，并按需要调整频率显示范围。&#10;具备 ICA 权益后，可从「工具 → ICA 成分分离」打开独立工作区，使用文件、原始波形片段或设备数据。</translation></message>
    <message><source>app.help.body.markers</source><translation>在「分析 → 事件标注」开启「标注模式」，点击波形并输入事件标签。也可在此查看时间、修改标签、删除标注或导出标注 CSV。&#10;导出脑电片段时，所选区间内的标注会一起保存。</translation></message>
    <message><source>app.help.topic.device</source><translation>设备与录制</translation></message>
    <message><source>app.help.body.device</source><translation>从「设备」打开连接窗口，选择模拟器或与设备匹配的连接方式。连接后可实时查看波形。&#10;使用录制控件选择保存位置并开始录制。暂停查看只冻结显示，采集和原始录制仍会继续。停止录制并保存后，可从「文件」打开录制文件夹回放。</translation></message>
    <message><source>app.help.topic.export</source><translation>数据导出与 Pro</translation></message>
    <message><source>app.help.body.export</source><translation>打开「文件 → 导出片段」，选择起止时间、输出格式（EDF、HDF5 或 CSV）和数据类型，再选择保存位置。默认导出原始数据。&#10;滤波数据导出属于 Pro 功能。未激活时该选项灰显。可在「帮助 → 激活 Pro」中使用独立的 Pro 许可证。波形预览、分析和原始导出仍可使用。</translation></message>
    <message><source>app.help.body.video</source><translation>从「文件」打开同步视频。「偏移」填写视频第一帧对应的脑电时间（秒）。例如视频比脑电晚 2 秒开始，填 +2；早 2 秒开始，填 −2。点击「应用」完成对齐。视频位置和倍速跟随脑电回放。&#10;拖动「视频同步」的标题栏或点击「弹出」可打开独立窗口。将标题栏拖回波形下方，或点击「归位」恢复停靠。</translation></message>
    <message><source>app.help.topic.interface</source><translation>界面与资源监控</translation></message>
    <message><source>app.help.body.interface</source><translation>从「视图」显示或隐藏通道、分析和视频面板。「语言」和「主题」分别切换界面语言及亮色、暗色外观。&#10;波形工具栏旁的 CPU 和内存条显示整机用量。用量不超过 50% 为绿色，超过 50% 至 80% 为橙色，超过 80% 为红色。资源持续偏高时，可缩短显示时间窗或暂停不需要的分析。</translation></message>
    <message>
      <source>app.theme.light</source>
      <translation>亮色</translation>
    </message>
    <message>
      <source>app.theme.dark</source>
      <translation>暗色</translation>
    </message>
    <message>
      <source>app.view.channels</source>
      <translation>通道面板</translation>
    </message>
    <message>
      <source>app.view.markers</source>
      <translation>标注面板</translation>
    </message>
    <message>
      <source>app.view.analysis</source>
      <translation>分析面板</translation>
    </message>
    <message>
      <source>app.view.video</source>
      <translation>视频面板</translation>
    </message>
    <message>
      <source>app.status.mode.idle</source>
      <translation>空闲</translation>
    </message>
    <message>
      <source>app.status.mode.playback</source>
      <translation>回放</translation>
    </message>
    <message>
      <source>app.status.mode.recording</source>
      <translation>录制</translation>
    </message>
    <message>
      <source>app.action.open</source>
      <translation>打开数据文件…</translation>
    </message>
    <message>
      <source>app.action.quit</source>
      <translation>退出</translation>
    </message>
    <message>
      <source>app.dialog.open_title</source>
      <translation>打开数据文件</translation>
    </message>
    <message>
      <source>app.dialog.open_filter</source>
      <translation>脑电文件 (*.csv *.h5 *.hdf5 manifest.json *.edf *.bdf *.vhdr *.set *.fif);;所有文件 (*)</translation>
    </message>
    <message>
      <source>app.browser.previous</source>
      <translation>上一窗口</translation>
    </message>
    <message>
      <source>app.browser.next</source>
      <translation>下一窗口</translation>
    </message>
    <message>
      <source>app.browser.position</source>
      <translation>起始</translation>
    </message>
    <message>
      <source>app.browser.window</source>
      <translation>窗口</translation>
    </message>
    <message>
      <source>app.browser.amplitude</source>
      <translation>幅值</translation>
    </message>
    <message>
      <source>app.browser.channels</source>
      <translation>通道</translation>
    </message>
    <message>
      <source>app.status.ready</source>
      <translation>就绪</translation>
    </message>
    <message>
      <source>app.status.sidecar_connecting</source>
      <translation>正在连接边车</translation>
    </message>
    <message>
      <source>app.status.sidecar_connected</source>
      <translation>边车已连接</translation>
    </message>
    <message>
      <source>app.status.sidecar_failed</source>
      <translation>边车连接失败：{error}</translation>
    </message>
    <message>
      <source>app.status.file_opening</source>
      <translation>正在打开 {path}</translation>
    </message>
    <message>
      <source>app.status.file_failed</source>
      <translation>打开文件失败：{error}</translation>
    </message>
    <message>
      <source>app.status.file_opened</source>
      <translation>{format} | {fs} Hz | {n_channels} 通道</translation>
    </message>
    <message>
      <source>app.status.file_window</source>
      <translation>{format} | {t0}-{t1} 秒 | +/-{amplitude} uV | {n_visible} 个可见通道</translation>
    </message>
    <message>
      <source>app.processing.reference</source>
      <translation>参考</translation>
    </message>
    <message>
      <source>app.processing.ref.raw</source>
      <translation>原始</translation>
    </message>
    <message>
      <source>app.processing.ref.car</source>
      <translation>CAR</translation>
    </message>
    <message>
      <source>app.processing.ref.bipolar</source>
      <translation>双极</translation>
    </message>
    <message>
      <source>app.processing.notch</source>
      <translation>陷波滤波</translation>
    </message>
    <message>
      <source>app.processing.harmonics</source>
      <translation>谐波</translation>
    </message>
    <message>
      <source>app.processing.bandpass</source>
      <translation>全局带通</translation>
    </message>
    <message>
      <source>app.processing.panel</source>
      <translation>信号预处理</translation>
    </message>
    <message>
      <source>app.processing.apply_to_selected</source>
      <translation>应用到选中通道</translation>
    </message>
    <message>
      <source>app.processing.clear_per_channel</source>
      <translation>清除每通道覆盖</translation>
    </message>
    <message>
      <source>app.language.zh_CN</source>
      <translation>简体中文</translation>
    </message>
    <message>
      <source>app.language.zh_TW</source>
      <translation>繁体中文</translation>
    </message>
    <message>
      <source>app.language.en_US</source>
      <translation>English</translation>
    </message>
    <message>
      <source>app.language.ja_JP</source>
      <translation>日本語</translation>
    </message>
    <message>
      <source>app.language.pseudo</source>
      <translation>伪本地化</translation>
    </message>
    <message>
      <source>error.protocol.invalid_json</source>
      <translation>协议消息不是有效的 JSON</translation>
    </message>
    <message>
      <source>error.protocol.missing_field</source>
      <translation>协议消息缺少字段：{field}</translation>
    </message>
    <message>
      <source>error.protocol.unknown_method</source>
      <translation>未知协议方法：{method}</translation>
    </message>
    <message>
      <source>error.protocol.version_mismatch</source>
      <translation>协议版本不一致，期望 {expected}，实际 {actual}</translation>
    </message>
    <message>
      <source>error.protocol.invalid_params</source>
      <translation>协议参数无效：{field}，{reason}</translation>
    </message>
    <message>
      <source>error.file.not_found</source>
      <translation>文件不存在：{path}</translation>
    </message>
    <message>
      <source>error.reader.unsupported_format</source>
      <translation>暂不支持该文件格式：{path}，后缀 {suffix}</translation>
    </message>
    <message><source>error.csv.marker_table</source><translation>该 CSV 是事件标注表，不包含连续信号：{path}。</translation></message>
    <message><source>error.csv.missing_time_column</source><translation>CSV 缺少时间列 time_s：{path}。</translation></message>
    <message><source>error.csv.no_signal_columns</source><translation>CSV 没有信号列：{path}。</translation></message>
    <message><source>error.csv.invalid_signal_value</source><translation>CSV 信号值无效：{path}，列 {column}，数据行 {row}。</translation></message>
    <message><source>error.csv.invalid_time_axis</source><translation>CSV 时间轴无效；time_s 必须为有限且严格递增的数值：{path}。</translation></message>
    <message><source>error.csv.no_samples</source><translation>CSV 不包含信号样本：{path}。</translation></message>

    <message>
      <source>error.reader.open_failed</source>
      <translation>读取器失败：{reason}</translation>
    </message>
    <message>
      <source>error.reader.optional_dependency_missing</source>
      <translation>读取器缺少可选依赖 {dependency}：{path}（{reason}）</translation>
    </message>
    <message>
      <source>error.reader.session_not_found</source>
      <translation>文件会话不存在：{handle}</translation>
    </message>
    <message>
      <source>error.reader.slice_out_of_range</source>
      <translation>切片超出文件时长：{handle}，{t0}-{t1}，时长 {duration}</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_start_failed</source>
      <translation>无法启动边车：{reason}</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_timeout</source>
      <translation>边车操作超时：{operation}，{timeout_ms} ms</translation>
    </message>
    <message>
      <source>error.ipc.sidecar_exited</source>
      <translation>边车异常退出，退出码：{exit_code}</translation>
    </message>
    <message>
      <source>error.sidecar.initialization_failed</source>
      <translation>边车初始化失败：{reason}</translation>
    </message>
    <message>
      <source>error.license.missing</source>
      <translation>缺少离线授权文件：{path}</translation>
    </message>
    <message>
      <source>error.license.invalid_signature</source>
      <translation>离线授权签名无效：{reason}</translation>
    </message>
    <message>
      <source>error.license.expired</source>
      <translation>离线授权已过期：{expires_at}</translation>
    </message>
    <message>
      <source>error.license.clock_rollback</source>
      <translation>电脑时间比上次使用时更早。请把系统时间调准后重新打开软件。上次使用：{last_seen_utc}，当前时间：{current_utc}。</translation>
    </message>
    <message>
      <source>error.license.clock_state_missing</source>
      <translation>本机授权记录异常。联网后会自动重新获取授权；无法联网请联系管理员。</translation>
    </message>
    <message>
      <source>error.license.clock_state_corrupted</source>
      <translation>本机授权记录异常。联网后会自动重新获取授权；无法联网请联系管理员。</translation>
    </message>
    <message>
      <source>error.license.clock_state_write_failed</source>
      <translation>无法保存授权，请检查用户目录是否可写。</translation>
    </message>
    <message>
      <source>error.license.save_failed</source>
      <translation>无法保存授权，请检查用户目录是否可写。</translation>
    </message>
    <message>
      <source>error.internal.unexpected</source>
      <translation>内部错误：{operation}</translation>
    </message>
    <message>
      <source>app.analysis.panel</source>
      <translation>分析</translation>
    </message>
    <message>
      <source>app.analysis.psd</source>
      <translation>功率谱密度</translation>
    </message>
    <message>
      <source>app.analysis.fft</source>
      <translation>FFT 幅度谱</translation>
    </message>
    <message>
      <source>app.analysis.stft</source>
      <translation>STFT 时频图</translation>
    </message>
    <message>
      <source>app.analysis.trend</source>
      <translation>频段功率趋势</translation>
    </message>
    <message>
      <source>app.analysis.coherence</source>
      <translation>相干性</translation>
    </message>
    <message>
      <source>app.analysis.db</source>
      <translation>功率谱密度 (dB)</translation>
    </message>
    <message>
      <source>app.analysis.psd_unit</source>
      <translation>功率谱密度 (μV²/Hz)</translation>
    </message>
    <message>
      <source>app.analysis.welch</source>
      <translation>Welch 功率谱</translation>
    </message>
    <message>
      <source>app.analysis.db_display</source>
      <translation>dB 显示</translation>
    </message>
    <message>
      <source>app.analysis.high_time</source>
      <translation>高时间分辨率</translation>
    </message>
    <message>
      <source>app.analysis.balanced</source>
      <translation>平衡</translation>
    </message>
    <message>
      <source>app.analysis.high_frequency</source>
      <translation>高频率分辨率</translation>
    </message>
    <message>
      <source>error.analysis.same_channel</source>
      <translation>请选择两个不同的通道。</translation>
    </message>
    <message>
      <source>error.analysis.failed</source>
      <translation>分析失败。</translation>
    </message>
    <message>
      <source>error.analysis.invalid_input</source>
      <translation>分析输入无效。</translation>
    </message>
    <message>
      <source>error.analysis.invalid_channel</source>
      <translation>分析通道无效。</translation>
    </message>
    <message>
      <source>app.analysis.amplitude</source>
      <translation>幅度 (μV)</translation>
    </message>
    <message>
      <source>app.analysis.time</source>
      <translation>时间 (s)</translation>
    </message>
    <message>
      <source>app.analysis.frequency</source>
      <translation>频率 (Hz)</translation>
    </message>
    <message>
      <source>app.analysis.empty</source>
      <translation>暂无分析数据</translation>
    </message>
    <message><source>app.playback.play</source><translation>播放</translation></message>
    <message><source>app.playback.pause</source><translation>暂停</translation></message>
    <message><source>app.processing.move_panel</source><translation>拖动手柄移动，拖回右下角停靠。也可双击手柄或按 Home 恢复。</translation></message>
    <message><source>app.playback.speed</source><translation>倍速</translation></message>
    <message><source>app.marker.mode</source><translation>标注模式</translation></message>
    <message><source>app.marker.mode_tooltip</source><translation>点击波形添加事件标注</translation></message>
    <message><source>app.marker.panel</source><translation>事件标注</translation></message>
    <message><source>app.marker.time</source><translation>时间 (s)</translation></message>
    <message><source>app.marker.label</source><translation>标签</translation></message>
    <message><source>app.marker.color</source><translation>颜色</translation></message>
    <message><source>app.marker.delete</source><translation>删除选中</translation></message>
    <message><source>app.marker.clear</source><translation>清空全部</translation></message>
    <message><source>app.marker.export</source><translation>导出 CSV</translation></message>
    <message><source>app.marker.add_title</source><translation>添加标注</translation></message>
    <message><source>app.marker.add_prompt</source><translation>时间：{time} 秒；请输入标签（可留空）</translation></message>
    <message><source>app.video.dock</source><translation>归位</translation></message>
    <message><source>app.video.undock</source><translation>弹出</translation></message>
    <message><source>app.video.hide</source><translation>隐藏视频面板</translation></message>
    <message><source>app.video.drag_hint</source><translation>拖动标题栏移动视频窗口。拖回波形下方即可归位。</translation></message>
    <message><source>app.video.panel</source><translation>视频同步</translation></message>
    <message><source>app.video.open</source><translation>打开视频</translation></message>
    <message><source>app.video.offset</source><translation>偏移</translation></message>
    <message><source>app.video.offset_tooltip</source><translation>视频第一帧对应的 EEG 时间</translation></message>
    <message><source>app.video.apply</source><translation>应用</translation></message>
    <message><source>app.video.apply_tooltip</source><translation>应用偏移并同步到当前 EEG 时间</translation></message>
    <message><source>app.video.not_loaded</source><translation>未加载视频</translation></message>
    <message><source>app.video.filter</source><translation>视频文件 (*.mp4 *.avi *.mov *.mkv *.wmv *.m4v);;所有文件 (*)</translation></message>
    <message><source>app.video.loaded</source><translation>已加载视频：{name}</translation></message>
    <message><source>app.video.offset_applied</source><translation>已应用视频偏移：{offset} 秒</translation></message>
    <message><source>app.video.load_failed</source><translation>无法加载视频：{detail}</translation></message>
    <message><source>app.record.start</source><translation>开始录制</translation></message>
    <message><source>app.record.stop</source><translation>停止录制</translation></message>
    <message><source>app.record.started</source><translation>录制已开始</translation></message>
    <message><source>app.record.completed</source><translation>录制完成：{samples} 个样本</translation></message>
    <message><source>app.record.no_file</source><translation>请先打开 EEG 文件</translation></message>
    <message><source>app.record.metadata</source><translation>录制元数据</translation></message>
    <message><source>app.record.animal_id</source><translation>动物编号</translation></message>
    <message><source>app.record.exp_type</source><translation>实验类型</translation></message>
    <message><source>app.record.notes</source><translation>备注</translation></message>
    <message><source>app.record.output_dir</source><translation>选择录制目录</translation></message>
    <message><source>app.record.status</source><translation>REC {elapsed}；样本 {samples}；丢弃 {dropped}</translation></message>
    <message><source>app.record.low_disk</source><translation>磁盘空间低于 500 MiB；REC {elapsed}；样本 {samples}；丢弃 {dropped}</translation></message>
    <message><source>app.export.action</source><translation>导出片段</translation></message>
    <message><source>app.export.format</source><translation>输出格式</translation></message>
    <message><source>app.export.data</source><translation>输出数据</translation></message>
    <message><source>app.export.raw</source><translation>原始数据</translation></message>
    <message><source>app.export.filtered</source><translation>滤波数据</translation></message>
    <message><source>app.export.format_mismatch</source><translation>文件扩展名需与所选的 {format} 格式一致。</translation></message>
    <message><source>app.signal.preview_settings</source><translation>波形预览设置</translation></message>
    <message><source>app.pro.activate</source><translation>激活 Pro</translation></message>
    <message><source>app.pro.activated</source><translation>Pro 已激活。</translation></message>
    <message><source>app.pro.unconfigured</source><translation>此安装包暂不支持激活 Pro。请联系管理员获取支持 Pro 授权的安装包。</translation></message>
    <message><source>error.export.pro_required</source><translation>Pro 版本功能</translation></message>
    <message><source>error.analysis.pro_required</source><translation>Pro 版本功能</translation></message>
    <message><source>app.brand.wordmark</source><translation>BoundFree</translation></message>
    <message><source>app.ica.title</source><translation>ICA 成分分离</translation></message>
    <message><source>app.ica.use_browser</source><translation>使用当前波形的原始片段</translation></message>
    <message><source>app.export.title</source><translation>导出 EEG 片段</translation></message>
    <message><source>app.export.start</source><translation>开始时间（秒）</translation></message>
    <message><source>app.export.end</source><translation>结束时间（秒）</translation></message>
    <message><source>app.export.filter</source><translation>EDF (*.edf);;HDF5 (*.h5 *.hdf5);;CSV (*.csv)</translation></message>
    <message><source>app.export.running</source><translation>正在导出片段</translation></message>
    <message><source>app.export.completed</source><translation>导出完成：{path}</translation></message>
    <message><source>error.ipc.invalid_frame</source><translation>边车数据帧无效：{reason}</translation></message>
    <message><source>error.record.invalid_state</source><translation>当前状态不能录制：{state}</translation></message>
    <message><source>error.record.session_not_found</source><translation>录制会话不存在：{handle}</translation></message>
    <message><source>error.record.open_failed</source><translation>无法在 {path} 创建录制文件：{reason}</translation></message>
    <message><source>error.record.invalid_chunk</source><translation>录制数据块无效：{reason}</translation></message>
    <message><source>error.record.writer_failed</source><translation>录制会话 {handle} 写入失败：{reason}</translation></message>
    <message><source>error.record.close_timeout</source><translation>录制会话 {handle} 未能在 {timeout_ms} 毫秒内关闭</translation></message>
    <message><source>error.export.invalid_range</source><translation>导出范围 {t0}–{t1} 秒超出时长 {duration} 秒</translation></message>
    <message><source>error.export.unsupported_format</source><translation>导出路径 {path} 的格式 {suffix} 不受支持</translation></message>
    <message><source>error.export.busy</source><translation>已有导出任务正在运行</translation></message>
    <message><source>error.export.failed</source><translation>片段导出到 {path} 失败：{reason}</translation></message>
    <message><source>app.license.title</source><translation>BoundFree-EEG/ECoG 离线授权</translation></message>
    <message><source>app.license.prompt</source><translation>机器码：{machine_id}&#10;&#10;当前状态：{error}&#10;&#10;请输入离线许可证：</translation></message>
    <message><source>app.license.save_failed</source><translation>许可证有效，但无法保存授权文件。</translation></message>
    <message><source>app.license.activated</source><translation>离线授权已激活。</translation></message>
    <message><source>app.activation.title</source><translation>激活 BoundFree-EEG/ECoG</translation></message>
    <message><source>app.activation.revoked_on_server</source><translation>本机授权已被管理员停用，需要重新激活才能继续使用。</translation></message>
    <message><source>app.activation.machine_id_label</source><translation>本机机器码</translation></message>
    <message><source>app.activation.copy</source><translation>复制</translation></message>
    <message><source>app.activation.copied</source><translation>已复制</translation></message>
    <message><source>app.activation.request</source><translation>申请授权</translation></message>
    <message><source>app.activation.org_name</source><translation>单位或联系人（选填）</translation></message>
    <message><source>app.activation.approval_hint</source><translation>管理员审批通过后自动激活。</translation></message>
    <message><source>app.activation.offline_section</source><translation>无法联网？使用离线许可证</translation></message>
    <message><source>app.activation.offline_license_label</source><translation>离线许可证</translation></message>
    <message><source>app.activation.paste_placeholder</source><translation>粘贴管理员提供的许可证</translation></message>
    <message><source>app.activation.activate_btn</source><translation>激活</translation></message>
    <message><source>app.activation.activated</source><translation>激活成功，授权有效期至 {expires_at}。</translation></message>
    <message><source>app.activation.status_waiting</source><translation>已提交申请，等待管理员审批。通过后会自动激活，也可以先关闭软件，下次打开时自动检查。</translation></message>
    <message><source>app.activation.status_refresh</source><translation>立即检查</translation></message>
    <message><source>app.activation.retry</source><translation>重试</translation></message>
    <message><source>app.activation.network_unavailable</source><translation>连不上授权服务器。请检查网络后重试，或使用离线许可证。</translation></message>
    <message><source>app.activation.registering</source><translation>正在提交申请…</translation></message>
    <message><source>app.activation.activating</source><translation>正在激活…</translation></message>
    <message><source>app.activation.checking</source><translation>正在检查授权状态…</translation></message>
    <message><source>app.activation.status_expired</source><translation>授权已到期。请联系管理员续期，续期后点击“立即检查”。</translation></message>
    <message><source>app.activation.status_revoked</source><translation>授权已被管理员停用。如有疑问请联系管理员。</translation></message>
    <message><source>app.activation.status_rejected</source><translation>申请未通过。如有疑问请联系管理员。</translation></message>
    <message><source>app.activation.invalid_key</source><translation>许可证无效，请确认已完整复制。</translation></message>
    <message><source>app.activation.local_expired</source><translation>本机授权已于 {expires_at} 到期。</translation></message>
    <message><source>app.activation.wrong_machine</source><translation>这份许可证属于另一台电脑，不能在本机使用。</translation></message>
    <message><source>app.activation.empty_license</source><translation>请先粘贴许可证。</translation></message>
    <message><source>app.activation.machine_id_unavailable</source><translation>读取不到本机机器码，无法激活。请联系管理员。</translation></message>
    <message><source>app.activation.status_machine_already_bound</source><translation>本机已绑定其他授权，请联系管理员处理。</translation></message>
    <message><source>app.activation.request_failed</source><translation>请求没有成功，请稍后重试。</translation></message>
    <message><source>app.activation.error_signing_failed</source><translation>服务器暂时无法签发授权，请联系管理员。</translation></message>
    <message><source>app.activation.error_invalid_machine_id</source><translation>本机机器码无效，请联系管理员。</translation></message>
    <message><source>app.activation.error_rate_limited</source><translation>操作太频繁，请 {retry_after} 秒后再试。</translation></message>
    <message><source>app.browser.auto_amplitude</source><translation>自动幅值</translation></message>
    <message><source>app.processing.per_channel</source><translation>逐通道带通</translation></message>
    <message><source>app.processing.inherit</source><translation>继承全局</translation></message>
    <message><source>app.processing.disabled</source><translation>关闭</translation></message>
    <message><source>app.processing.enabled</source><translation>启用</translation></message>
    <message><source>app.processing.low</source><translation>低频</translation></message>
    <message><source>app.processing.high</source><translation>高频</translation></message>
    <message><source>app.processing.invalid_range</source><translation>须满足 0 &lt; 低频 &lt; 高频 &lt; {nyquist} Hz</translation></message>
    <message><source>app.status.file_window_auto</source><translation>{format} | {t0}-{t1} 秒 | 自动幅值 | {n_visible} 个可见通道</translation></message>
    <message><source>app.record.browse</source><translation>浏览…</translation></message>
    <message><source>app.record.cancel</source><translation>取消</translation></message>
    <message><source>app.record.directory_invalid</source><translation>请选择已存在且可写的文件夹。</translation></message>
    <message><source>app.analysis.pending</source><translation>正在计算…</translation></message>
    <message><source>app.analysis.ready</source><translation>分析就绪</translation></message>
    <message><source>app.analysis.failed</source><translation>分析失败：{reason}</translation></message>
    <message><source>app.analysis.context</source><translation>{channel} · {start}–{end} 秒</translation></message>
    <message><source>app.analysis.trend_unit</source><translation>频带功率 (µV²)</translation></message>
    <message><source>app.analysis.band_legend</source><translation>{band}：{low}–{high} Hz</translation></message>
    <message><source>app.analysis.db_unit</source><translation>功率谱密度 (dB re 1 µV²/Hz)</translation></message>
    <message><source>app.analysis.color_range</source><translation>{min}–{max} dB re 1 µV²/Hz</translation></message>
    <message><source>app.analysis.band</source><translation>频段</translation></message>
    <message>
      <source>app.processing.scope</source>
      <translation>作用于波形与全部分析</translation>
    </message>
    <message>
      <source>app.processing.reference_section</source>
      <translation>重参考</translation>
    </message>
    <message>
      <source>app.processing.default_scope</source>
      <translation>默认应用于全部通道</translation>
    </message>
    <message>
      <source>app.processing.automatic</source>
      <translation>修改后自动更新波形与分析</translation>
    </message>
    <message>
      <source>app.processing.notch_band</source>
      <translation>陷波频率 {index}</translation>
    </message>
    <message>
      <source>app.workspace.waveform</source>
      <translation>波形</translation>
    </message>
    <message>
      <source>app.analysis.channel_a</source>
      <translation>通道 A</translation>
    </message>
    <message>
      <source>app.analysis.channel_b</source>
      <translation>通道 B</translation>
    </message>
    <message>
      <source>app.analysis.frequency_limit</source>
      <translation>频率上限</translation>
    </message>
    <message>
      <source>app.processing.notch_summary</source>
      <translation>陷波 {frequencies} Hz</translation>
    </message>
    <message>
      <source>app.processing.bandpass_summary</source>
      <translation>带通 {low}–{high} Hz</translation>
    </message>
    <message>
      <source>app.processing.overrides_summary</source>
      <translation>{count} 个逐通道设置</translation>
    </message>
    <message>
      <source>app.processing.harmonics_summary</source>
      <translation>谐波至 {multiple} 倍频</translation>
    </message>
    <message>
      <source>app.status.signal_info</source>
      <translation>{format} · {channels} 个可见通道 · {fs} Hz</translation>
    </message>
    <message>
      <source>app.signal.data</source>
      <translation>数据</translation>
    </message>
    <message>
      <source>app.signal.raw</source>
      <translation>原始波形</translation>
    </message>
    <message>
      <source>app.signal.processed</source>
      <translation>处理后波形</translation>
    </message>
    <message>
      <source>app.signal.mode_hint</source>
      <translation>切换波形与分析的数据来源；保留滤波和重参考设置。</translation>
    </message>
    <message>
      <source>app.export.choose_path</source>
      <translation>选择保存位置…</translation>
    </message>
    <message>
      <source>app.export.range_hint</source>
      <translation>结束时间必须大于开始时间。</translation>
    </message>
    <message>
      <source>app.export.raw_hint</source>
      <translation>导出原始数据和原始通道，不应用重参考或滤波。</translation>
    </message>
    <message>
      <source>app.export.processed_hint</source>
      <translation>按当前处理设置导出，保留处理后的通道名称；不受通道显隐和显示幅度影响。</translation>
    </message>
    <message>
      <source>app.separation.help</source>
      <translation>使用说明与采集信息</translation>
    </message>
    <message>
      <source>app.separation.rerun</source>
      <translation>重新分离</translation>
    </message>
    <message>
      <source>app.separation.rerun_help</source>
      <translation>重新计算当前区间，替换现有结果和人工标记。</translation>
    </message>
    <message>
      <source>app.separation.example_help</source>
      <translation>应用示例分类，结果支持撤销。</translation>
    </message>
    <message>
      <source>app.separation.next_export</source>
      <translation>已确认，可导出或重新分离。</translation>
    </message>
    <message>
      <source>app.separation.title</source>
      <translation>脑电 / 眼电 / 肌电分离</translation>
    </message>
    <message>
      <source>app.separation.subtitle</source>
      <translation>保留脑电候选与眼电估计，人工检查并减少肌电干扰</translation>
    </message>
    <message>
      <source>app.separation.back</source>
      <translation>返回浏览</translation>
    </message>
    <message>
      <source>app.separation.open</source>
      <translation>打开数据文件…</translation>
    </message>
    <message>
      <source>app.separation.no_source</source>
      <translation>未打开记录</translation>
    </message>
    <message>
      <source>app.separation.source_summary</source>
      <translation>{file}
{channels} 通道 · {seconds} 秒</translation>
    </message>
    <message>
      <source>app.separation.range</source>
      <translation>分析区间 · 开始时间 / 时长（5–120 秒）</translation>
    </message>
    <message>
      <source>app.separation.start_time</source>
      <translation>分析开始时间</translation>
    </message>
    <message>
      <source>app.separation.duration</source>
      <translation>分析时长</translation>
    </message>
    <message>
      <source>app.separation.roles_help</source>
      <translation>选择每个通道的用途。观测至少 2 个；参考只提供线索，不参与混合分离。多选通道可批量设置。</translation>
    </message>
    <message>
      <source>app.separation.channel</source>
      <translation>通道</translation>
    </message>
    <message>
      <source>app.separation.role</source>
      <translation>用途</translation>
    </message>
    <message>
      <source>app.separation.role_0</source>
      <translation>待确认</translation>
    </message>
    <message>
      <source>app.separation.role_1</source>
      <translation>参与分离</translation>
    </message>
    <message>
      <source>app.separation.role_2</source>
      <translation>眼电参考</translation>
    </message>
    <message>
      <source>app.separation.role_3</source>
      <translation>肌电参考</translation>
    </message>
    <message>
      <source>app.separation.role_4</source>
      <translation>排除</translation>
    </message>
    <message>
      <source>app.separation.bulk</source>
      <translation>应用用途</translation>
    </message>
    <message>
      <source>app.separation.advanced</source>
      <translation>采样率与陷波</translation>
    </message>
    <message>
      <source>app.separation.notch_off</source>
      <translation>陷波关闭</translation>
    </message>
    <message>
      <source>app.separation.notch</source>
      <translation>工频陷波</translation>
    </message>
    <message>
      <source>app.separation.output_rate</source>
      <translation>输出采样率</translation>
    </message>
    <message>
      <source>app.separation.preview_title</source>
      <translation>分组波形</translation>
    </message>
    <message>
      <source>app.separation.amplitude_mode</source>
      <translation>幅度标尺</translation>
    </message>
    <message>
      <source>app.separation.amplitude_shared</source>
      <translation>统一标尺</translation>
    </message>
    <message>
      <source>app.separation.amplitude_individual</source>
      <translation>各组适配</translation>
    </message>
    <message>
      <source>app.separation.amplitude_zoom</source>
      <translation>显示放大</translation>
    </message>
    <message>
      <source>app.separation.amplitude_help_shared</source>
      <translation>各组使用同一 µV 标尺，可直接比较幅度。放大只改变显示。</translation>
    </message>
    <message>
      <source>app.separation.amplitude_help_individual</source>
      <translation>各组独立缩放，波形高度不可直接比较。</translation>
    </message>
    <message>
      <source>app.separation.peak_to_peak</source>
      <translation>峰峰值 {value} µV</translation>
    </message>
    <message>
      <source>app.separation.small_wave</source>
      <translation>波形较小，可放大查看</translation>
    </message>
    <message>
      <source>app.separation.clipped_wave</source>
      <translation>部分波形超出显示范围，请减小放大倍数</translation>
    </message>
    <message>
      <source>app.separation.splitter_help</source>
      <translation>拖动分隔条调整区域大小；聚焦后可使用对应方向键</translation>
    </message>
    <message>
      <source>app.separation.bulk_selection</source>
      <translation>已选 {count} 个通道</translation>
    </message>
    <message>
      <source>app.separation.bulk_role</source>
      <translation>批量通道用途</translation>
    </message>
    <message>
      <source>app.separation.preview_channel</source>
      <translation>查看通道</translation>
    </message>
    <message>
      <source>app.separation.display_window_visible</source>
      <translation>每屏显示</translation>
    </message>
    <message>
      <source>app.separation.waveform_zoom</source>
      <translation>波形放大</translation>
    </message>
    <message>
      <source>app.separation.play</source>
      <translation>播放</translation>
    </message>
    <message>
      <source>app.separation.pause</source>
      <translation>暂停</translation>
    </message>
    <message>
      <source>app.separation.restart</source>
      <translation>回到开头</translation>
    </message>
    <message>
      <source>app.separation.playback_position</source>
      <translation>播放位置 {current} / {total}</translation>
    </message>
    <message>
      <source>app.separation.playback_help</source>
      <translation>播放已分离的结果；不重新运行分析。</translation>
    </message>
    <message>
      <source>app.separation.cursor_time</source>
      <translation>游标 {time} s</translation>
    </message>
    <message>
      <source>app.separation.playback_end</source>
      <translation>已到分析区间末尾</translation>
    </message>
    <message>
      <source>app.separation.browser_workspace</source>
      <translation>波形浏览</translation>
    </message>
    <message>
      <source>app.separation.separation_workspace</source>
      <translation>脑电 / 眼电 / 肌电分离</translation>
    </message>
    <message>
      <source>app.separation.workspace_navigation</source>
      <translation>工作区</translation>
    </message>
    <message>
      <source>app.separation.browser_workspace_help</source>
      <translation>切换至波形与频谱页面，保留分离结果。浏览记录通过文件菜单加载。</translation>
    </message>
    <message>
      <source>app.separation.zoom_factor</source>
      <translation>{value} 倍</translation>
    </message>
    <message>
      <source>app.separation.display_window</source>
      <translation>预览窗口时长（不改变分析区间）</translation>
    </message>
    <message>
      <source>app.separation.preview_position</source>
      <translation>预览位置</translation>
    </message>
    <message>
      <source>app.separation.evidence_title</source>
      <translation>成分检查</translation>
    </message>
    <message>
      <source>app.separation.component</source>
      <translation>成分</translation>
    </message>
    <message>
      <source>app.separation.source</source>
      <translation>人工判断</translation>
    </message>
    <message>
      <source>app.separation.group_0</source>
      <translation>脑电候选</translation>
    </message>
    <message>
      <source>app.separation.group_1</source>
      <translation>眼电估计</translation>
    </message>
    <message>
      <source>app.separation.group_2</source>
      <translation>肌电贡献</translation>
    </message>
    <message>
      <source>app.separation.group_3</source>
      <translation>未确定</translation>
    </message>
    <message>
      <source>app.separation.undo</source>
      <translation>撤销上次判断</translation>
    </message>
    <message>
      <source>app.separation.clues_empty</source>
      <translation>分离完成后，选择一个成分查看线索。</translation>
    </message>
    <message>
      <source>app.separation.clues</source>
      <translation>参考指标
眼电参考相关：{eye}
肌电参考相关：{muscle}
高频功率占比：{high}%
结合波形、频谱与实验记录评估。</translation>
    </message>
    <message>
      <source>app.separation.source_caption</source>
      <translation>成分采用任意单位。编号随模型变化，分类实时更新预览。</translation>
    </message>
    <message>
      <source>app.separation.confirmed</source>
      <translation>已检查成分</translation>
    </message>
    <message>
      <source>app.separation.confirmation_help</source>
      <translation>确认后启用导出。修改分类后需重新确认。</translation>
    </message>
    <message>
      <source>app.separation.cancel</source>
      <translation>取消当前任务</translation>
    </message>
    <message>
      <source>app.separation.retry</source>
      <translation>重试…</translation>
    </message>
    <message>
      <source>app.separation.start</source>
      <translation>开始分离</translation>
    </message>
    <message>
      <source>app.separation.export</source>
      <translation>导出结果…</translation>
    </message>
    <message>
      <source>app.separation.next_busy</source>
      <translation>正在处理。可以取消，已完成的结果会保留。</translation>
    </message>
    <message>
      <source>app.separation.next_open</source>
      <translation>打开记录，或先试用教学记录。</translation>
    </message>
    <message>
      <source>app.separation.next_roles</source>
      <translation>请确认通道用途，至少选择两路参与分离。</translation>
    </message>
    <message>
      <source>app.separation.next_range</source>
      <translation>请选 2–32 个观测通道，并确保 5–120 秒分析区间未超出记录。</translation>
    </message>
    <message>
      <source>app.separation.next_start</source>
      <translation>已就绪，可以开始分离。</translation>
    </message>
    <message>
      <source>app.separation.next_review</source>
      <translation>检查成分后勾选「已检查成分」，即可导出。</translation>
    </message>
    <message>
      <source>app.separation.progress_inspecting</source>
      <translation>正在检查记录、单位和通道…</translation>
    </message>
    <message>
      <source>app.separation.progress_running</source>
      <translation>正在读取所选区间并分离…</translation>
    </message>
    <message>
      <source>app.separation.progress_exporting</source>
      <translation>正在准备导出文件…</translation>
    </message>
    <message>
      <source>app.separation.progress_publishing</source>
      <translation>正在完成保存，请稍候…</translation>
    </message>
    <message>
      <source>app.separation.setup_notice</source>
      <translation>分析设置独立保存。修改输入将清除已有结果。源文件保持只读。</translation>
    </message>
    <message>
      <source>app.separation.review_notice</source>
      <translation>初始分类为“未确定”。各组结果由人工分类生成，来源有待实验验证。</translation>
    </message>
    <message>
      <source>app.separation.exported</source>
      <translation>已导出到 {path}</translation>
    </message>
    <message>
      <source>app.separation.error_generic</source>
      <translation>操作未完成（{code}）。请检查输入或选择新的保存位置后重试。</translation>
    </message>
    <message>
      <source>app.separation.analysis_trace</source>
      <translation>分析输入 · µV · 含均值</translation>
    </message>
    <message>
      <source>app.separation.component_trace</source>
      <translation>所选成分 · 任意单位</translation>
    </message>
    <message>
      <source>app.separation.spectrum</source>
      <translation>整段功率谱密度 · 任意单位²/Hz</translation>
    </message>
    <message>
      <source>app.separation.no_result</source>
      <translation>分离后显示波形</translation>
    </message>
    <message>
      <source>app.separation.empty_group</source>
      <translation>暂无成分</translation>
    </message>
    <message>
      <source>app.separation.export_title</source>
      <translation>检查导出清单</translation>
    </message>
    <message>
      <source>app.separation.export_notice</source>
      <translation>导出 7 份 CSV 和分析清单；请选择新文件夹，不覆盖已有结果。</translation>
    </message>
    <message>
      <source>app.separation.choose_export</source>
      <translation>选择保存位置…</translation>
    </message>
    <message>
      <source>app.separation.export_parent</source>
      <translation>选择保存位置</translation>
    </message>
    <message>
      <source>app.separation.new_directory</source>
      <translation>新建分析结果文件夹（请输入尚不存在的名称）</translation>
    </message>
    <message>
      <source>error.analysis.invalid_request</source>
      <translation>请检查通道用途、分析区间与采样率设置后重试。

field: {field}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.source_invalid</source>
      <translation>无法使用这份记录。请检查文件是否完整，并确认格式、时间轴和通道单位受支持。

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.unsupported_source</source>
      <translation>当前记录格式或保存方式尚不支持分析，请选择受支持的离线记录。

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.source_changed</source>
      <translation>分析期间原始记录发生变化。请重新打开记录并分离。

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.unknown_unit</source>
      <translation>无法确认通道单位，暂不进行分析。请为原始文件补全受支持的物理单位。

unit: {unit}</translation>
    </message>
    <message>
      <source>error.analysis.discontinuous_time</source>
      <translation>所选区间存在时间中断。请选择一段连续记录后重试。

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.resource_limit</source>
      <translation>所选数据超过处理上限。请缩短区间、减少观测通道或降低输出采样率。

bytes: {bytes}, limit_bytes: {limit_bytes}</translation>
    </message>
    <message>
      <source>error.analysis.handle_not_found</source>
      <translation>分析记录已关闭。请重新打开记录后重试。

handle: {handle}</translation>
    </message>
    <message>
      <source>error.analysis.export_failed</source>
      <translation>保存未完成。请检查磁盘空间与目录写入权限，然后选择新位置重试。

path: {path}, reason: {reason}</translation>
    </message>
    <message>
      <source>error.analysis.reconstruction_failed</source>
      <translation>重建校验未通过，本次结果未导出。请重新分析，保留原始记录用于排查。

error_uV: {error_uV}</translation>
    </message>
    <message>
      <source>error.analysis.destination_exists</source>
      <translation>目标名称已存在。请选择一个尚不存在的新结果文件夹名称。

path: {path}</translation>
    </message>
    <message>
      <source>error.analysis.invalid_range</source>
      <translation>分析区间超出记录或长度不符合要求。请选择记录内 5–120 秒的连续区间。</translation>
    </message>
    <message>
      <source>error.analysis.missing_context</source>
      <translation>区间边缘缺少滤波所需数据，请调整分析开始时间或缩短区间。</translation>
    </message>
    <message>
      <source>error.analysis.input_too_large</source>
      <translation>分析数据量过大，请缩短区间或减少观测通道。</translation>
    </message>
    <message>
      <source>error.analysis.flat_channel</source>
      <translation>观测通道包含恒定或近乎无变化的信号。请排除该通道后重试。</translation>
    </message>
    <message>
      <source>error.analysis.low_rank</source>
      <translation>观测通道过于相似，无法稳定分离。请移除重复通道或选择另一段记录。</translation>
    </message>
    <message>
      <source>error.analysis.not_converged</source>
      <translation>本次分离未收敛，未生成结果。请换一段记录或调整观测通道后重试。</translation>
    </message>
    <message>
      <source>error.analysis.non_finite</source>
      <translation>记录中出现非有限数值，分析已停止。请检查原始数据。</translation>
    </message>
    <message>
      <source>error.analysis.cancelled</source>
      <translation>任务已取消，可以调整设置后重试。</translation>
    </message>
    <message>
      <source>app.separation.no_reference</source>
      <translation>未提供参考</translation>
    </message>
    <message>
      <source>app.separation.open_teaching</source>
      <translation>加载内置分离示例</translation>
    </message>
    <message>
      <source>app.separation.example_labels</source>
      <translation>应用教学标记</translation>
    </message>
    <message>
      <source>app.separation.teaching_notice</source>
      <translation>合成教学数据，仅供练习。</translation>
    </message>
    <message>
      <source>app.separation.unknown</source>
      <translation>未知</translation>
    </message>
    <message>
      <source>app.separation.hardware</source>
      <translation>硬件参考：{reference}
采集带宽：{lower} – {upper} Hz
软件无法恢复采集时已滤除的频率。</translation>
    </message>
    <message>
      <source>error.analysis.adc_saturation</source>
      <translation>原始观测信号出现采集饱和，请选择未饱和区间或排除受影响通道后重试。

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
      <translation>确认 CSV 物理单位</translation>
    </message>
    <message>
      <source>app.separation.unit_required</source>
      <translation>CSV 缺少物理单位。选择采集单位后继续；单位未知时需核对数据来源。</translation>
    </message>
    <message>
      <source>app.separation.next_rate</source>
      <translation>输出采样率不能高于原始采样率。请选择 250 Hz 或 500 Hz；原始记录低于 250 Hz 时，请选择另一份记录。</translation>
    </message>
    <message>
      <source>app.separation.next_selected</source>
      <translation>观测与参考总计最多 40 个通道。请将不需要的通道设为「排除」。</translation>
    </message>
    <message>
      <source>app.separation.evidence_details</source>
      <translation>参考线索与说明</translation>
    </message>
    <message>
      <source>app.capture.open</source>
      <translation>打开设备录制文件夹…</translation>
    </message>
    <message>
      <source>app.capture.view_recording</source>
      <translation>查看录制</translation>
    </message>
    <message>
      <source>app.capture.stream</source>
      <translation>数据流</translation>
    </message>
    <message>
      <source>app.capture.stream_description</source>
      <translation>{name} · {rate} Hz · {channels} 通道</translation>
    </message>
    <message>
      <source>app.capture.summary</source>
      <translation>采集记录回放 · {state} · 缺口记录 {gaps}</translation>
    </message>
    <message>
      <source>app.capture.complete</source>
      <translation>已完整保存</translation>
    </message>
    <message>
      <source>app.capture.partial</source>
      <translation>含未确认边界或缺口</translation>
    </message>
    <message>
      <source>app.capture.read_only_hint</source>
      <translation>当前按记录中的单位回放原始数据，并保留缺口信息；暂不支持直接处理或转换导出。</translation>
    </message>
    <message>
      <source>error.reader.capture_invalid</source>
      <translation>采集记录无法读取：{reason}</translation>
    </message>
    <message>
      <source>error.reader.capture_incomplete</source>
      <translation>录制尚未结束，请先停止录制再打开。</translation>
    </message>
    <message>
      <source>error.reader.capture_missing_manifest</source>
      <translation>缺少配套的 manifest.json，请选择完整的采集记录目录。</translation>
    </message>
    <message>
      <source>error.reader.capture_empty</source>
      <translation>这份录制没有可回放的样本。</translation>
    </message>
    <message>
      <source>error.reader.capture_corrupt_block</source>
      <translation>录制数据校验失败，样本位置：{sample_index}。</translation>
    </message>
    <message>
      <source>error.reader.capture_slice_too_large</source>
      <translation>回放窗口过大，请缩短时间窗后重试。</translation>
    </message>
    <message>
      <source>app.device.title</source>
      <translation>设备采集</translation>
    </message>
    <message>
      <source>app.device.device_heading</source>
      <translation>设备</translation>
    </message>
    <message>
      <source>app.device.settings</source>
      <translation>采集设置</translation>
    </message>
    <message>
      <source>app.device.sample_rate</source>
      <translation>采样率</translation>
    </message>
    <message>
      <source>app.device.apply</source>
      <translation>应用设置</translation>
    </message>
    <message>
      <source>app.device.unsupported</source>
      <translation>USB 和蓝牙设备适配暂不可用。</translation>
    </message>
    <message>
      <source>app.device.connection_accessible</source>
      <translation>连接或断开设备</translation>
    </message>
    <message>
      <source>app.device.trace_accessible</source>
      <translation>实时信号波形</translation>
    </message>
    <message>
      <source>app.device.choose_directory</source>
      <translation>选择录制保存位置</translation>
    </message>
    <message>
      <source>app.device.simulator_connected</source>
      <translation>模拟设备 · 已连接</translation>
    </message>
    <message>
      <source>app.device.simulator_disconnected</source>
      <translation>试用模拟设备</translation>
    </message>
    <message>
      <source>app.device.connecting</source>
      <translation>正在处理…</translation>
    </message>
    <message>
      <source>app.device.disconnect</source>
      <translation>断开连接</translation>
    </message>
    <message>
      <source>app.device.connect_simulator</source>
      <translation>连接模拟设备</translation>
    </message>
    <message>
      <source>app.device.stop_before_disconnect</source>
      <translation>请先停止采集和录制。</translation>
    </message>
    <message>
      <source>app.device.settings_unapplied</source>
      <translation>设置已修改，请先应用。</translation>
    </message>
    <message>
      <source>app.device.simulated_notice</source>
      <translation>模拟数据，采用估计时间基准。</translation>
    </message>
    <message>
      <source>app.device.stopping</source>
      <translation>正在停止…</translation>
    </message>
    <message>
      <source>app.device.cancel_start</source>
      <translation>取消启动</translation>
    </message>
    <message>
      <source>app.device.stop_and_save</source>
      <translation>停止采集并保存</translation>
    </message>
    <message>
      <source>app.device.stop</source>
      <translation>停止采集</translation>
    </message>
    <message>
      <source>app.device.start</source>
      <translation>开始采集</translation>
    </message>
    <message>
      <source>app.device.connect_first</source>
      <translation>请先连接设备。</translation>
    </message>
    <message>
      <source>app.device.finalizing</source>
      <translation>正在保存…</translation>
    </message>
    <message>
      <source>app.device.cancel_record</source>
      <translation>取消录制准备</translation>
    </message>
    <message>
      <source>app.device.stop_record</source>
      <translation>停止录制</translation>
    </message>
    <message>
      <source>app.device.start_record</source>
      <translation>开始录制</translation>
    </message>
    <message>
      <source>app.device.start_first</source>
      <translation>请先开始采集。</translation>
    </message>
    <message>
      <source>app.device.status_disconnected</source>
      <translation>未连接</translation>
    </message>
    <message>
      <source>app.device.status_starting</source>
      <translation>正在启动采集</translation>
    </message>
    <message>
      <source>app.device.status_streaming</source>
      <translation>采集中 · 模拟数据</translation>
    </message>
    <message>
      <source>app.device.status_stopping</source>
      <translation>正在停止采集</translation>
    </message>
    <message>
      <source>app.device.status_idle</source>
      <translation>已连接 · 空闲</translation>
    </message>
    <message>
      <source>app.device.status_faulted</source>
      <translation>采集已中断</translation>
    </message>
    <message>
      <source>app.device.gaps</source>
      <translation>缺失样本：{count}</translation>
    </message>
    <message>
      <source>app.device.gaps_unknown</source>
      <translation>缺失样本：{count}；部分缺口长度未知</translation>
    </message>
    <message>
      <source>app.device.signal_summary</source>
      <translation>{rate} Hz · {samples} 个样本 · {gaps}</translation>
    </message>
    <message>
      <source>app.device.record_off</source>
      <translation>尚未录制</translation>
    </message>
    <message>
      <source>app.device.record_opening</source>
      <translation>正在准备录制…</translation>
    </message>
    <message>
      <source>app.device.record_active</source>
      <translation>正在录制 · 已写入 {samples} 个样本 · {path}</translation>
    </message>
    <message>
      <source>app.device.record_finalizing</source>
      <translation>正在保存已接收的数据…</translation>
    </message>
    <message>
      <source>app.device.record_saved</source>
      <translation>录制已保存 · {path}</translation>
    </message>
    <message>
      <source>app.device.record_partial</source>
      <translation>录制已结束，数据不完整 · {path}</translation>
    </message>
    <message>
      <source>app.device.record_failed</source>
      <translation>录制因错误停止 · {path}</translation>
    </message>
    <message>
      <source>app.device.return_live</source>
      <translation>回到实时</translation>
    </message>
    <message>
      <source>app.device.freeze</source>
      <translation>暂停查看</translation>
    </message>
    <message>
      <source>app.device.frozen_notice</source>
      <translation>画面已暂停 · 采集继续</translation>
    </message>
    <message>
      <source>app.device.live_notice</source>
      <translation>实时跟随</translation>
    </message>
    <message>
      <source>app.device.global_warning</source>
      <translation>设备告警 · 返回</translation>
    </message>
    <message>
      <source>app.device.global_recording</source>
      <translation>正在录制 · 返回</translation>
    </message>
    <message>
      <source>app.device.global_active</source>
      <translation>采集中 · 返回</translation>
    </message>
    <message>
      <source>app.device.exit_title</source>
      <translation>设备任务进行中</translation>
    </message>
    <message>
      <source>app.device.exit_confirm</source>
      <translation>结束设备操作并保存已接收的录制数据后退出？</translation>
    </message>
    <message>
      <source>app.device.exit_failed_title</source>
      <translation>未能停止并保存</translation>
    </message>
    <message>
      <source>app.device.exit_failed</source>
      <translation>设备操作或录制未正常结束。已保存的数据会保留，仍然退出？</translation>
    </message>
    <message>
      <source>app.device.error_detail</source>
      <translation>操作失败，请检查设备或保存位置后重试。诊断代码：{code}</translation>
    </message>
    <message>
      <source>app.device.unknown_unit</source>
      <translation>单位未知</translation>
    </message>
    <message>
      <source>app.device.adaptive_scale</source>
      <translation>各通道独立自动缩放，波形高度不可直接比较。</translation>
    </message>
    <message>
      <source>app.device.channel_limit</source>
      <translation>显示前 {shown} 个通道，共 {total} 个。</translation>
    </message>
    <message>
      <source>app.device.record_empty</source>
      <translation>录制已结束，未录入样本 · {path}</translation>
    </message>
    <message>
      <source>app.device.global_saving</source>
      <translation>正在保存 · 返回</translation>
    </message>
    <message>
      <source>app.device.source</source>
      <translation>来源</translation>
    </message>
    <message>
      <source>app.device.source_simulator</source>
      <translation>本地模拟设备</translation>
    </message>
    <message>
      <source>app.device.source_tcp</source>
      <translation>BFSP TCP</translation>
    </message>
    <message>
      <source>app.device.host</source>
      <translation>主机名或 IP 地址</translation>
    </message>
    <message>
      <source>app.device.port</source>
      <translation>端口</translation>
    </message>
    <message>
      <source>app.device.expected_identity</source>
      <translation>预期设备标识（可选）</translation>
    </message>
    <message>
      <source>app.device.tcp_plaintext</source>
      <translation>TCP 未加密，请在可信网络中使用。</translation>
    </message>
    <message>
      <source>app.device.tcp_connected</source>
      <translation>TCP 已连接 · {device}</translation>
    </message>
    <message>
      <source>app.device.tcp_disconnected</source>
      <translation>BFSP 设备或网关</translation>
    </message>
    <message>
      <source>app.device.cancel_connection</source>
      <translation>取消连接</translation>
    </message>
    <message>
      <source>app.device.ble_title</source>
      <translation>BF4CH 低频蓝牙</translation>
    </message>
    <message>
      <source>app.device.ble_intro</source>
      <translation>EEG1、EEG2、EMG 三路台架测试，500 SPS，增益 12×。连接后手动开始。</translation>
    </message>
    <message>
      <source>app.device.ble_search</source>
      <translation>搜索设备</translation>
    </message>
    <message>
      <source>app.device.ble_cancel</source>
      <translation>停止搜索</translation>
    </message>
    <message>
      <source>app.device.ble_scanning</source>
      <translation>正在搜索附近的 BF4CH 设备…</translation>
    </message>
    <message>
      <source>app.device.ble_empty</source>
      <translation>未找到 BF4CH。请确认设备已上电，且未被其他程序连接。</translation>
    </message>
    <message>
      <source>app.device.ble_scan_error</source>
      <translation>搜索失败，请检查蓝牙开关和权限（{reason}）。</translation>
    </message>
    <message>
      <source>app.device.ble_disconnect_first</source>
      <translation>请先断开当前设备，再搜索蓝牙。</translation>
    </message>
    <message>
      <source>app.device.ble_connect</source>
      <translation>连接设备</translation>
    </message>
    <message>
      <source>app.device.ble_mode</source>
      <translation>选择测试模式</translation>
    </message>
    <message>
      <source>app.device.ble_short</source>
      <translation>内部短接</translation>
    </message>
    <message>
      <source>app.device.ble_square</source>
      <translation>内部方波</translation>
    </message>
    <message>
      <source>app.device.ble_start</source>
      <translation>开始测试</translation>
    </message>
    <message>
      <source>app.device.ble_safety</source>
      <translation>仅限台架。H1 空置，不接人或动物。拔掉 USB、充电线和烧录器，仅用独立电池。内部测试无法核验 AVDD。</translation>
    </message>
    <message>
      <source>app.device.ble_confirm</source>
      <translation>已确认上述条件，且启动时 C33 实测为 4.75–5.25 V</translation>
    </message>
    <message>
      <source>app.device.ble_starting</source>
      <translation>上电与基准检查（约 8–16 秒）</translation>
    </message>
    <message>
      <source>app.device.ble_streaming</source>
      <translation>采集中 · 蓝牙</translation>
    </message>
    <message>
      <source>error.device.bf4ch_failed</source>
      <translation>BF4CH 无法继续（{reason}）。请检查 v4 固件、电池、USB 和设备空闲状态。</translation>
    </message>
    <message>
      <source>error.device.bf4ch_unconfirmed</source>
      <translation>未确认 BF4CH 停采（{reason}）。板子可能仍在采集，请断开板端电源。</translation>
    </message>
    <message>
      <source>app.device.connect_tcp</source>
      <translation>连接 TCP</translation>
    </message>
    <message>
      <source>app.device.tcp_settings_notice</source>
      <translation>TCP 设备参数由设备决定，当前不可在此修改。</translation>
    </message>
    <message>
      <source>app.device.status_connecting</source>
      <translation>正在连接</translation>
    </message>
    <message>
      <source>app.device.status_streaming_tcp</source>
      <translation>采集中 · TCP</translation>
    </message>
    <message>
      <source>app.device.tcp_settings_available</source>
      <translation>所选采样率将由设备校验。</translation>
    </message>
    <message>
      <source>error.bfsp.invalid_frame</source>
      <translation>设备数据帧损坏或不连续。</translation>
    </message>
    <message>
      <source>error.protocol.invalid_frame</source>
      <translation>设备数据帧损坏或不连续。</translation>
    </message>
    <message>
      <source>error.protocol.sequence_gap</source>
      <translation>设备数据帧损坏或不连续。</translation>
    </message>
    <message>
      <source>error.bfsp.invalid_payload</source>
      <translation>设备消息不符合当前协议。</translation>
    </message>
    <message>
      <source>error.protocol.invalid_payload</source>
      <translation>设备消息不符合当前协议。</translation>
    </message>
    <message>
      <source>error.bfsp.version_mismatch</source>
      <translation>设备协议版本不兼容，请检查两端版本。</translation>
    </message>
    <message>
      <source>error.bfsp.limit_exceeded</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.protocol.limit_exceeded</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.capability.limit</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.acquisition.consumer_limit</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.acquisition.stream_limit</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.buffer.budget_exhausted</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.capture.backlog_overflow</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.recorder.queue_full</source>
      <translation>采集配置或缓冲超出可用容量，请降低负载后重试。</translation>
    </message>
    <message>
      <source>error.bfsp.timeout</source>
      <translation>设备响应超时，正在核实操作状态。</translation>
    </message>
    <message>
      <source>error.request.timeout</source>
      <translation>设备响应超时，正在核实操作状态。</translation>
    </message>
    <message>
      <source>error.bfsp.faulted</source>
      <translation>设备协议连接已停止，请重新连接。</translation>
    </message>
    <message>
      <source>error.capability.unsupported</source>
      <translation>当前设备或运行环境不支持此功能。</translation>
    </message>
    <message>
      <source>error.capture.unavailable</source>
      <translation>当前设备或运行环境不支持此功能。</translation>
    </message>
    <message>
      <source>error.device.busy</source>
      <translation>设备正在处理其他操作，请等待状态确认。</translation>
    </message>
    <message>
      <source>error.device.invalid_state</source>
      <translation>设备正在处理其他操作，请等待状态确认。</translation>
    </message>
    <message>
      <source>error.device.config_conflict</source>
      <translation>设备设置已变化或不受支持，请重新读取并应用设置。</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_configuration</source>
      <translation>设备设置已变化或不受支持，请重新读取并应用设置。</translation>
    </message>
    <message>
      <source>error.device.invalid_endpoint</source>
      <translation>连接地址或端口无效，请检查连接设置。</translation>
    </message>
    <message>
      <source>error.device.disconnected</source>
      <translation>设备连接已中断，请检查设备后重新连接。</translation>
    </message>
    <message>
      <source>error.device.identity_mismatch</source>
      <translation>设备数据与当前采集会话不一致。</translation>
    </message>
    <message>
      <source>error.acquisition.stale_block</source>
      <translation>设备数据与当前采集会话不一致。</translation>
    </message>
    <message>
      <source>error.acquisition.stale_capture</source>
      <translation>设备数据与当前采集会话不一致。</translation>
    </message>
    <message>
      <source>error.acquisition.stale_stream</source>
      <translation>设备数据与当前采集会话不一致。</translation>
    </message>
    <message>
      <source>error.acquisition.budget_mismatch</source>
      <translation>设备数据与当前采集会话不一致。</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_block</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_capture</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_descriptor</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.invalid_gap</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.overlap</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.counter_exhausted</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.buffer.allocation_failed</source>
      <translation>采集数据或描述无效，请检查设备配置。</translation>
    </message>
    <message>
      <source>error.acquisition.data_gap</source>
      <translation>采集存在数据缺口，结果中将保留缺失记录。</translation>
    </message>
    <message>
      <source>error.acquisition.stream_end_missing</source>
      <translation>采集存在数据缺口，结果中将保留缺失记录。</translation>
    </message>
    <message>
      <source>error.acquisition.no_data</source>
      <translation>设备已启动但尚未收到有效数据，请检查设备状态。</translation>
    </message>
    <message>
      <source>error.clock.discontinuity</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.frequency_changed</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.invalid_parameters</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.negative_rtt</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.out_of_order</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.out_of_range</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.clock.overflow</source>
      <translation>设备时间或同步测量不连续，请重新核实时钟。</translation>
    </message>
    <message>
      <source>error.capture.session_not_found</source>
      <translation>录制会话已失效，请重新开始录制。</translation>
    </message>
    <message>
      <source>error.capture.disk_full</source>
      <translation>磁盘空间不足，录制已停止；请检查已保存的数据。</translation>
    </message>
    <message>
      <source>error.capture.writer_failed</source>
      <translation>录制写入失败，请检查输出目录和已保存的数据。</translation>
    </message>
    <message>
      <source>error.request.conflict</source>
      <translation>操作编号与已有请求冲突，请核实设备状态。</translation>
    </message>
    <message>
      <source>app.device.relative_time_notice</source>
      <translation>时间轴为相对样本时间，不表示各流已同步。</translation>
    </message>
    <message>
      <source>app.device.signal_summary_multiple</source>
      <translation>多条信号流 · 累计 {samples} 个样本 · {gaps}</translation>
    </message>
    <message>
      <source>error.device.config_partial</source>
      <translation>设备设置只部分生效，请重新连接并读取实际设置。</translation>
    </message>
    <message>
      <source>app.device.stop_before_configure</source>
      <translation>修改设置前，请先停止采集。</translation>
    </message>
    <message>
      <source>app.device.list_title</source>
      <translation>设备总览</translation>
    </message>
    <message>
      <source>app.device.list_intro</source>
      <translation>添加新连接，或重新连接已保存的设备。</translation>
    </message>
    <message>
      <source>app.device.add_device</source>
      <translation>添加设备</translation>
    </message>
    <message>
      <source>app.device.rt_description</source>
      <translation>8 或 16 通道 · Wi-Fi 热点连接</translation>
    </message>
    <message>
      <source>app.device.select_connect</source>
      <translation>配置连接</translation>
    </message>
    <message>
      <source>app.device.use_simulator</source>
      <translation>使用模拟设备</translation>
    </message>
    <message>
      <source>app.device.use_tcp</source>
      <translation>BFSP TCP（高级）</translation>
    </message>
    <message>
      <source>app.device.view_current</source>
      <translation>查看当前采集</translation>
    </message>
    <message>
      <source>app.device.recent_heading</source>
      <translation>已保存的设备</translation>
    </message>
    <message>
      <source>app.device.recent_empty</source>
      <translation>尚未保存设备。RT-BCI 成功连接后，会在这里保存连接配置，方便下次使用。</translation>
    </message>
    <message>
      <source>app.device.recent_detail</source>
      <translation>RT-BCI · Wi-Fi · 上次验证 {date} · 未实时检测</translation>
    </message>
    <message>
      <source>app.device.reconnect</source>
      <translation>重新连接</translation>
    </message>
    <message>
      <source>app.device.back_to_list</source>
      <translation>返回设备总览</translation>
    </message>
    <message>
      <source>app.device.profile_invalid</source>
      <translation>部分保存的设备记录无效或不受支持，已忽略。</translation>
    </message>
    <message>
      <source>app.device.profile_unavailable</source>
      <translation>无法读取或保存设备配置，原有文件已保留。</translation>
    </message>
    <message>
      <source>app.device.switch_blocked</source>
      <translation>切换设备或 Wi-Fi 前，请先停止采集并完成录制。</translation>
    </message>
    <message>
      <source>app.device.wifi_title</source>
      <translation>连接 RT-BCI</translation>
    </message>
    <message>
      <source>app.device.wifi_open_settings</source>
      <translation>打开 Wi-Fi 设置</translation>
    </message>
    <message>
      <source>app.device.wifi_retry</source>
      <translation>重试检测</translation>
    </message>
    <message>
      <source>app.device.wifi_advanced</source>
      <translation>高级设置</translation>
    </message>
    <message>
      <source>app.device.wifi_name</source>
      <translation>设备名称</translation>
    </message>
    <message>
      <source>app.device.wifi_channels</source>
      <translation>强制通道数（仅识别失败时使用）</translation>
    </message>
    <message>
      <source>app.device.wifi_choose_channels</source>
      <translation>自动</translation>
    </message>
    <message>
      <source>app.device.wifi_host</source>
      <translation>设备地址</translation>
    </message>
    <message>
      <source>app.device.wifi_http_port</source>
      <translation>设备 HTTP 端口</translation>
    </message>
    <message>
      <source>app.device.wifi_listen_port</source>
      <translation>电脑数据监听端口</translation>
    </message>
    <message>
      <source>app.device.wifi_local</source>
      <translation>设备回连的电脑地址</translation>
    </message>
    <message>
      <source>app.device.wifi_auto</source>
      <translation>自动</translation>
    </message>
    <message>
      <source>app.device.wifi_gain</source>
      <translation>声明的增益</translation>
    </message>
    <message>
      <source>app.device.wifi_raw_count</source>
      <translation>原始计数（未确认）</translation>
    </message>
    <message>
      <source>app.device.wifi_reference</source>
      <translation>声明的参考电压</translation>
    </message>
    <message>
      <source>app.device.wifi_response</source>
      <translation>设备有响应</translation>
    </message>
    <message>
      <source>app.device.wifi_probing</source>
      <translation>正在检测设备…</translation>
    </message>
    <message>
      <source>app.device.wifi_waiting</source>
      <translation>尚未检测到设备</translation>
    </message>
    <message>
      <source>app.device.wifi_response_detail</source>
      <translation>设备已响应，确认通道数后即可连接。</translation>
    </message>
    <message>
      <source>app.device.wifi_hotspot_help</source>
      <translation>请在系统 Wi-Fi 设置中连接设备热点（例如 OpenBCI-RYTY）。返回后自动检测，无需互联网。</translation>
    </message>
    <message>
      <source>app.device.wifi_route_detected</source>
      <translation>检测到的本地路由：{address}</translation>
    </message>
    <message>
      <source>app.device.wifi_raw_gain</source>
      <translation>增益尚未确认，将以原始计数显示和录制。</translation>
    </message>
    <message>
      <source>app.device.wifi_declared_gain</source>
      <translation>增益和参考电压由用户声明，未经硬件验证。</translation>
    </message>
    <message>
      <source>app.device.wifi_settings_failed</source>
      <translation>无法打开系统 Wi-Fi 设置，请手动在系统设置中连接设备热点。</translation>
    </message>
    <message>
      <source>app.device.wifi_connect</source>
      <translation>连接并查看波形</translation>
    </message>
    <message>
      <source>app.device.wifi_connected</source>
      <translation>RT-BCI · 已连接</translation>
    </message>
    <message>
      <source>app.device.wifi_disconnected</source>
      <translation>RT-BCI · 未连接</translation>
    </message>
    <message>
      <source>app.device.wifi_config_unverified</source>
      <translation>设备配置尚未验证；所选参数为请求值。</translation>
    </message>
    <message>
      <source>app.device.wifi_requested</source>
      <translation>请求采样率：{rate} Hz</translation>
    </message>
    <message>
      <source>app.device.status_streaming_wifi</source>
      <translation>正在采集 RT-BCI 数据</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_probing</source>
      <translation>正在检测设备…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_stopping</source>
      <translation>正在停止设备之前的数据流…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_listening</source>
      <translation>正在打开数据监听…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_waiting</source>
      <translation>正在等待设备数据连接…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_configuring</source>
      <translation>正在应用请求参数…</translation>
    </message>
    <message>
      <source>app.device.wifi_phase_ready</source>
      <translation>设备已就绪</translation>
    </message>
    <message>
      <source>app.device.rt_name</source>
      <translation>RT-BCI</translation>
    </message>
    <message>
      <source>error.device.rt_bci_http</source>
      <translation>设备请求失败。请检查电源、Wi-Fi 和设备地址后重试。</translation>
    </message>
    <message>
      <source>error.device.rt_bci_incompatible</source>
      <translation>响应不是兼容的 RT-BCI 设备。请检查地址和设备。</translation>
    </message>
    <message>
      <source>error.device.rt_bci_callback</source>
      <translation>无法建立设备数据连接，请检查本机地址和监听端口。</translation>
    </message>
    <message>
      <source>error.device.rt_bci_invalid_data</source>
      <translation>设备数据流无效或未按预期结束，请检查设备并重新连接。</translation>
    </message>
    <message>
      <source>app.device.manager_title</source>
      <translation>设备管理中心</translation>
    </message>
    <message>
      <source>app.device.manager_intro</source>
      <translation>连接后自动显示设备波形。</translation>
    </message>
    <message>
      <source>app.device.manager_navigation</source>
      <translation>连接管理</translation>
    </message>
    <message>
      <source>app.device.manager_single</source>
      <translation>当前支持单台设备连接。已保存的设备需重新检测。</translation>
    </message>
    <message>
      <source>app.device.manager_overview</source>
      <translation>设备总览</translation>
    </message>
    <message>
      <source>app.device.manager_current</source>
      <translation>当前设备：{device}</translation>
    </message>
    <message>
      <source>app.device.manager_no_connection</source>
      <translation>选择设备进行连接。</translation>
    </message>
    <message>
      <source>app.device.manager_tcp_title</source>
      <translation>BFSP TCP 连接</translation>
    </message>
    <message>
      <source>app.device.manager_tcp_intro</source>
      <translation>填写支持 BFSP 协议的设备地址。RT-BCI 请使用左侧专用入口。</translation>
    </message>
    <message>
      <source>app.device.manager_simulator_intro</source>
      <translation>无需硬件即可体验连接、实时波形与原始数据录制。此入口产生模拟信号。</translation>
    </message>
    <message>
      <source>app.device.manager_wifi_network</source>
      <translation>1 · 连接设备热点</translation>
    </message>
    <message>
      <source>app.device.manager_wifi_parameters</source>
      <translation>2 · 确认采集参数</translation>
    </message>
    <message>
      <source>app.device.next_network</source>
      <translation>连接设备热点后，将自动检测设备响应。</translation>
    </message>
    <message>
      <source>app.device.next_connect</source>
      <translation>连接后自动显示波形；录制需单独开始。</translation>
    </message>
    <message>
      <source>app.device.remove_profile</source>
      <translation>移除</translation>
    </message>
    <message>
      <source>app.device.remove_profile_help</source>
      <translation>仅移除此保存记录，当前连接与采集继续。</translation>
    </message>
    <message>
      <source>app.device.connections</source>
      <translation>连接设备</translation>
    </message>
    <message>
      <source>app.device.file_waveform</source>
      <translation>文件波形</translation>
    </message>
    <message>
      <source>app.device.signal_amplitude</source>
      <translation>幅值（各通道单位）</translation>
    </message>
    <message>
      <source>app.device.view_help</source>
      <translation>操作说明</translation>
    </message>
    <message>
      <source>app.device.view_window</source>
      <translation>时间窗</translation>
    </message>
    <message>
      <source>app.device.view_seconds</source>
      <translation>{seconds} 秒</translation>
    </message>
    <message>
      <source>app.device.view_channels</source>
      <translation>显示通道</translation>
    </message>
    <message>
      <source>app.device.view_all_channels</source>
      <translation>全部通道</translation>
    </message>
    <message>
      <source>app.device.view_only_hint</source>
      <translation>仅调整显示，不改变原始样本和录制。
Ctrl＋滚轮：时间缩放；Shift＋滚轮：幅值缩放；普通滚轮：滚动通道。
点击波形后，空格：暂停／回到实时；＋／－：时间缩放；0 或双击：重置视图。
暂停后可拖动，或用左右方向键查看缓存中的局部数据。</translation>
    </message>
    <message>
      <source>app.device.view_paused</source>
      <translation>画面已暂停</translation>
    </message>
    <message>
      <source>app.device.view_waiting</source>
      <translation>等待设备数据</translation>
    </message>
    <message>
      <source>app.device.view_stopped</source>
      <translation>采集已停止 · 保留最后波形</translation>
    </message>
    <message>
      <source>app.device.view_reset</source>
      <translation>重置视图</translation>
    </message>
    <message>
      <source>app.device.view_gain</source>
      <translation>纵向 ×{gain}</translation>
    </message>
    <message>
      <source>app.device.live_advanced</source>
      <translation>采集设置</translation>
    </message>
    <message>
      <source>app.device.connection_advanced</source>
      <translation>高级连接方式</translation>
    </message>
    <message>
      <source>app.device.status_streaming_live</source>
      <translation>正在接收设备信号</translation>
    </message>
    <message>
      <source>app.device.status_connection_failed</source>
      <translation>连接失败</translation>
    </message>
    <message>
      <source>app.device.status_start_failed</source>
      <translation>启动采集失败</translation>
    </message>
    <message>
      <source>app.device.copy_diagnostics</source>
      <translation>复制诊断信息</translation>
    </message>
    <message>
      <source>app.device.request_detail</source>
      <translation>{method} {path}：{result}</translation>
    </message>
    <message>
      <source>app.device.request_timeout</source>
      <translation>请求超时</translation>
    </message>
    <message>
      <source>app.device.request_rejected</source>
      <translation>设备拒绝请求</translation>
    </message>
    <message>
      <source>app.device.request_transport</source>
      <translation>网络连接失败</translation>
    </message>
    <message>
      <source>app.device.callback_detail</source>
      <translation>设备需要回连本机 {address}:{port}。请允许此测试版应用通过 Windows 防火墙接收入站连接，并检查所选网卡。</translation>
    </message>
    <message>
      <source>app.device.response_detail</source>
      <translation>设备拒绝原因：{detail}</translation>
    </message>
    <message>
      <source>app.device.open_logs</source>
      <translation>打开日志</translation>
    </message>
    <message>
      <source>app.device.logs_unavailable</source>
      <translation>无法打开采集日志位置：{path}</translation>
    </message>
    <message><source>app.signal.offline_mode</source><translation>片段滤波</translation></message>
    <message><source>app.signal.causal_mode</source><translation>连续滤波</translation></message>
    <message><source>app.signal.execution_mode</source><translation>滤波方式</translation></message>
    <message><source>app.signal.offline_mode_hint</source><translation>适合查看文件：对当前片段做零相位滤波，片段两端可能受影响。</translation></message>
    <message><source>app.signal.causal_mode_hint</source><translation>适合实时采集：以因果方式连续处理新样本，滤波可能造成时间偏移。</translation></message>
    <message><source>app.signal.live_tools</source><translation>实时信号 · 使用完整样本处理和分析</translation></message>
    <message><source>app.signal.shared_tools</source><translation>处理、显示和分析使用同一信号视窗，原始录制独立保存。</translation></message>
    <message><source>app.signal.continuous_segment</source><translation>当前使用视窗内最长的有效连续片段。</translation></message>
    <message><source>app.signal.amplitude_unit</source><translation>幅值 ({unit})</translation></message>
    <message><source>app.signal.power_unit</source><translation>频带功率 ({unit}²)</translation></message>
    <message><source>app.signal.psd_unit</source><translation>功率谱密度 ({unit}²/Hz)</translation></message>
    <message><source>app.signal.db_unit</source><translation>功率谱密度 (dB re 1 {unit}²/Hz)</translation></message>
    <message><source>error.signal.no_samples</source><translation>等待有效样本。</translation></message>
    <message><source>error.signal.window_too_large</source><translation>该视窗数据量过大，请缩短时间窗或减少通道。</translation></message>
    <message><source>error.signal.incompatible_units</source><translation>重参考需要单位兼容的通道；请切换原始参考或选择同一单位的数据流。</translation></message>
    <message><source>error.signal.invalid_window</source><translation>信号视窗无效，无法作为完整样本进行处理。</translation></message>
    <message><source>error.signal.insufficient_continuous_data</source><translation>有效连续样本不足，请扩大时间窗或选择其他片段。</translation></message>
    <message><source>app.signal.separate_selection</source><translation>分离当前片段</translation></message>
    <message><source>app.separation.selection_source</source><translation>当前信号选区</translation></message>
    <message><source>app.separation.selection_hint</source><translation>当前选区的独立分析快照，原始数据保持不变。</translation></message>
    <message><source>app.signal.window</source><translation>{format} | {t0}-{t1} 秒 | +/-{amplitude} {unit} | {n_visible} 个可见通道</translation></message>
    <message><source>app.signal.color_range</source><translation>{min}–{max} dB re 1 {unit}²/Hz</translation></message>
    <message><source>error.signal.invalid_filter_parameters</source><translation>滤波频率须为正数并低于当前采样率的一半，带通低频还须小于高频。</translation></message>
    <message><source>app.separation.device_snapshot</source><translation>获取设备片段</translation></message>
    <message><source>app.separation.device_snapshot_help</source><translation>获取所选数据流最近最多 10 秒的连续原始数据，至少需要 5 秒。新片段替换旧结果与标记；同一数据流保留通道用途。采集和录制继续。</translation></message>
    <message><source>app.separation.connect_device</source><translation>连接设备…</translation></message>
    <message><source>app.separation.device_stream</source><translation>设备数据流</translation></message>
    <message><source>app.separation.device_available</source><translation>可取样设备：{device}</translation></message>
    <message><source>app.separation.device_unavailable</source><translation>设备连接统一在菜单栏“设备”中管理。</translation></message>
    <message><source>app.separation.progress_snapshot</source><translation>正在获取分析片段…</translation></message>
    <message><source>app.separation.simulated_source</source><translation>模拟：{device}</translation></message>
    <message><source>app.separation.snapshot_interval</source><translation>源区间 {start}–{end} 秒 · {unit} · float32 输入快照</translation></message>
    <message><source>app.separation.next_choose_input</source><translation>打开文件，或获取设备片段。</translation></message>
      <message><source>app.separation.live_start</source><translation>开始连续 ICA</translation></message>
    <message><source>app.separation.live_stop</source><translation>停止连续显示</translation></message>
    <message><source>app.separation.live_help</source><translation>将已检查的固定 ICA 模型应用到新信号。使用同一设备的 250 或 500 Hz 原始信号，建模输出率须与设备一致，陷波关闭。</translation></message>
    <message><source>app.separation.live_connect</source><translation>连接设备后，获取片段建立 ICA 模型。</translation></message>
    <message><source>app.separation.live_prepare</source><translation>获取设备片段 → 设置观测通道 → 开始分离。</translation></message>
    <message><source>app.separation.live_incompatible</source><translation>请用当前设备重新建模：设备与输出均为 250 或 500 Hz，采样率一致，陷波关闭。</translation></message>
    <message><source>app.separation.live_review</source><translation>检查并标记成分，勾选“已检查成分”，再开始连续显示。</translation></message>
    <message><source>app.separation.live_ready</source><translation>模型已就绪，可连续显示新信号。</translation></message>
    <message><source>app.separation.live_running</source><translation>连续显示中 · 更新至 {seconds} s · 固定模型</translation></message>
    <message><source>app.separation.live_gaps</source><translation>连续显示中 · 更新至 {seconds} s · 缺口处断开</translation></message>
    <message><source>app.separation.live_collecting</source><translation>等待连续信号：{seconds} / 5.0 s；采集和录制继续，可取消。</translation></message>
    <message><source>app.separation.live_scores</source><translation>连续波形使用固定模型；停止连续显示后可查看建模片段的评分与线索。</translation></message>
    <message><source>app.separation.all_observations</source><translation>全部设为观测通道</translation></message>
    <message><source>app.separation.all_observations_help</source><translation>仅在这些通道都是有效的混合信号时使用；坏通道和参考通道请单独调整。</translation></message>
    <message><source>app.separation.live_analysis_trace</source><translation>输入（减建模均值）</translation></message>
    <message><source>app.separation.live_spectrum</source><translation>当前连续片段功率谱 · 任意单位²/Hz</translation></message>
    <message><source>app.separation.workflow_step_1</source><translation>1. 准备信号</translation></message>
    <message><source>app.separation.workflow_step_2</source><translation>2. 建立模型</translation></message>
    <message><source>app.separation.workflow_step_3</source><translation>3. 检查成分</translation></message>
    <message><source>app.separation.workflow_step_4</source><translation>4. 查看结果</translation></message>
    <message><source>app.separation.prepare_calibration</source><translation>获取建模片段</translation></message>
    <message><source>app.separation.retake_calibration</source><translation>重新获取建模片段</translation></message>
    <message><source>app.separation.fit_model</source><translation>建立分离模型</translation></message>
    <message><source>app.separation.workflow_empty</source><translation>从“设备”连接设备，或从“文件”打开数据文件、加载内置分离示例。</translation></message>
    <message><source>app.separation.workflow_prepare</source><translation>使用已连接设备的信号，获取至少 5 秒连续数据用于建模。</translation></message>
    <message><source>app.separation.workflow_wait</source><translation>正在准备建模信号，采集和原始录制继续。</translation></message>
    <message><source>app.separation.workflow_review</source><translation>检查右侧成分，标记脑电、眼电、肌电或未确定，再勾选“已检查成分”。</translation></message>
    <message><source>app.separation.workflow_live</source><translation>检查已完成：可开始连续 ICA 查看新信号，或导出建模片段。</translation></message>
    <message><source>app.separation.workflow_fit</source><translation>通道与区间已就绪，点击“建立分离模型”。</translation></message>
    <message><source>app.separation.active_input</source><translation>当前分析输入</translation></message>
    <message><source>app.separation.help_open</source><translation>使用说明</translation></message>
    <message><source>app.separation.role_help_open</source><translation>通道用途说明</translation></message>
    <message><source>app.separation.metadata_open</source><translation>采集信息…</translation></message>
    <message><source>app.separation.shortcuts_open</source><translation>快捷操作</translation></message>
    <message><source>app.separation.help_close</source><translation>关闭</translation></message>
    <message><source>app.separation.help_title</source><translation>分离操作说明与采集信息</translation></message>
    <message><source>app.separation.help_tab_0</source><translation>操作步骤</translation></message>
    <message><source>app.separation.help_tab_1</source><translation>通道用途</translation></message>
    <message><source>app.separation.help_tab_2</source><translation>波形操作</translation></message>
    <message><source>app.separation.help_tab_3</source><translation>采集信息</translation></message>
    <message><source>app.separation.guide_steps</source><translation>1. 准备信号
通过“设备”连接采集设备，或从“文件”加载数据。指定通道用途，至少两路参与分离。

2. 建立模型
设置分析区间，开始分离。内置示例可使用预设参数。

3. 检查成分
结合波形、频谱与参考线索，为各 IC 分类。

4. 查看结果
勾选“已检查成分”，确认分组并启用导出。设备连续处理需点击“开始连续 ICA”。

连续模式要求设备与模型采样率一致（250/500 Hz），陷波关闭。</translation></message>
    <message><source>app.separation.roles_intro</source><translation>至少选择两路通道参与分离。参考通道用于辅助分类。</translation></message>
    <message><source>app.separation.view_shortcuts</source><translation>波形获得焦点后，快捷键生效。

Ctrl＋滚轮：围绕鼠标位置缩放时间轴
Shift＋滚轮：缩放幅值
＋／－：缩放时间轴
↑／↓：缩放幅值
←／→ 或左键拖动：平移离线或已暂停的窗口
0 或双击：恢复 10 秒窗口、1 倍幅值
空格：播放／暂停离线结果，暂停／继续连续查看

连续查看跟随最新信号。暂停时保留当前画面，采集、处理与原始录制继续；恢复后返回最新帧。分析区间在左侧设置。</translation></message>
    <message><source>app.separation.window_value</source><translation>{seconds} 秒</translation></message>
    <message><source>app.separation.acquisition_summary</source><translation>当前输入：{source}
采样率：{rate} Hz
通道数：{channels}
时长：{seconds} 秒
单位：{unit}</translation></message>
    <message><source>app.separation.role_help_0</source><translation>指定通道用途后可开始分离。</translation></message>
    <message><source>app.separation.role_help_1</source><translation>用于 ICA 拟合的观测通道，可包含脑电、眼电与肌电混合信号。</translation></message>
    <message><source>app.separation.role_help_2</source><translation>眼部活动参考，用于辅助识别眼电成分，独立于 ICA 拟合。</translation></message>
    <message><source>app.separation.role_help_3</source><translation>肌肉活动参考，用于辅助识别肌电成分，独立于 ICA 拟合。</translation></message>
    <message><source>app.separation.role_help_4</source><translation>本次分析忽略该通道，适用于断线、饱和或接触不良的通道。</translation></message>
    <message><source>app.separation.view_hint</source><translation>Ctrl＋滚轮缩放时间，Shift＋滚轮缩放幅值。完整快捷键见“使用说明 → 波形操作”。</translation></message>
    <message><source>app.separation.view_pause</source><translation>暂停查看</translation></message>
    <message><source>app.separation.view_resume</source><translation>继续查看</translation></message>
    <message><source>app.separation.view_wait</source><translation>分离结果尚未就绪</translation></message>
    <message><source>app.separation.view_frozen</source><translation>连续 ICA · 已暂停查看（{seconds} 秒）</translation></message>
    <message><source>app.separation.view_offline_playing</source><translation>离线分离结果 · 播放中</translation></message>
    <message><source>app.separation.view_offline_paused</source><translation>离线分离结果 · 已暂停</translation></message>
    <message><source>app.separation.help_tab_4</source><translation>成分检查</translation></message>
    <message><source>app.separation.review_hint</source><translation>选择 IC 查看波形，通过单选项设置分类。</translation></message>
    <message><source>app.separation.review_empty</source><translation>建立模型后可检查和分类 IC 成分。</translation></message>
    <message><source>app.separation.review_confirm_hint</source><translation>勾选确认，进入第 4 步。支持保留未确定成分。</translation></message>
    <message><source>app.separation.review_steps</source><translation>成分检查
IC 表示独立成分，幅度采用任意单位。
选择 IC，查看下方波形与频谱。参考相关性和高频占比可辅助判断。</translation></message>
    <message><source>app.separation.group_help_0</source><translation>经人工检查的脑电候选成分。</translation></message>
    <message><source>app.separation.group_help_1</source><translation>与眼部活动或眼电参考相关的成分。</translation></message>
    <message><source>app.separation.group_help_2</source><translation>与肌肉活动或肌电参考相关的成分。</translation></message>
    <message><source>app.separation.group_help_3</source><translation>来源暂未确定，信号保留在未确定组。</translation></message>
    <message><source>app.separation.review_finish</source><translation>分组结果
分类后，中间波形同步更新。空组显示“暂无成分”。“查看通道”切换投影的观测通道。“撤销上次判断”恢复上一分类。

结果确认
勾选“已检查成分”，进入第 4 步并启用导出。修改分类后需重新确认。各组标签反映人工判断，来源仍需结合实验验证。

连续处理
设备模型满足条件时可启动连续 ICA。导出范围为建模片段。

练习数据
内置分离示例支持教学标记。模拟设备用于流程验证。</translation></message>
    <message><source>app.separation.component_classification</source><translation>IC {component} 的人工分类</translation></message>
    <message><source>app.separation.component_trace_selected</source><translation>IC {component} · 任意单位</translation></message>
    <message><source>app.device.simulator_profile</source><translation>模拟信号</translation></message>
    <message><source>app.device.simulator_ica</source><translation>ICA 混合信号</translation></message>
    <message><source>app.device.simulator_periodic</source><translation>周期波形</translation></message>
    <message><source>app.device.simulator_ica_hint</source><translation>三路混合信号，配有眼电与肌电参考通道。</translation></message>
    <message><source>app.device.simulator_periodic_hint</source><translation>四路周期波形，用于采集与频谱测试。</translation></message>
    <message><source>app.separation.simulator_notice</source><translation>ICA 合成信号：三路混合、眼电参考、肌电参考。</translation></message>
    <message><source>app.separation.selected_component</source><translation>IC {component} / {count}</translation></message>
    <message><source>app.separation.select_component</source><translation>选择 IC</translation></message>
    <message><source>app.separation.previous_component</source><translation>上一个</translation></message>
    <message><source>app.separation.next_component</source><translation>下一个</translation></message>
    <message><source>app.separation.input_channel_trace</source><translation>分析输入 · {channel} · {unit} · 含均值</translation></message>
    <message><source>app.separation.live_input_channel_trace</source><translation>输入（减建模均值）· {channel} · {unit}</translation></message>
    <message><source>app.separation.group_channel_trace</source><translation>{group} · {channel} · {components} · {unit}</translation></message>
    <message><source>app.separation.component_view_0</source><translation>IC 波形</translation></message>
    <message><source>app.separation.component_view_1</source><translation>频谱</translation></message>
    <message><source>app.separation.component_view_2</source><translation>参考指标</translation></message>
    <message><source>app.separation.undo_compact</source><translation>撤销判断</translation></message>
    <message><source>app.separation.example_labels_compact</source><translation>应用示例标记</translation></message>
    <message><source>app.separation.component_contribution</source><translation>{components} 贡献</translation></message>
    <message><source>app.separation.axis_time</source><translation>时间 (s)</translation></message>
    <message><source>app.separation.axis_frequency</source><translation>频率 (Hz)</translation></message>
    <message><source>app.separation.axis_amplitude</source><translation>幅值 ({unit})</translation></message>
    <message><source>app.separation.axis_psd</source><translation>PSD (a.u.²/Hz)</translation></message>
    <message><source>app.separation.component_plot_controls</source><translation>Ctrl＋滚轮：缩放时间；Shift＋滚轮：缩放 IC 幅值；拖动：平移；双击或 0：重置。a.u. 表示任意单位。</translation></message>
    <message><source>app.browser.view_hint</source><translation>仅调整显示，不改变原始样本和导出数据。
Ctrl＋滚轮：围绕指针缩放时间；Shift＋滚轮：缩放幅值；普通滚轮：滚动通道。
点击波形后，空格：播放／暂停；＋／－：时间缩放；0 或双击：恢复10秒窗口和1倍幅值。
暂停播放且未开启标注时，可拖动或用左右方向键浏览文件。</translation></message>
    <message><source>app.separation.feedback_error</source><translation>错误：{message}</translation></message>
    <message><source>app.separation.feedback_warning</source><translation>注意：{message}</translation></message>
    <message><source>app.separation.next_observations</source><translation>请选择 2–32 路参与分离的观测通道；参考通道不计入观测数量。</translation></message>
    <message><source>app.device.detecting_channels</source><translation>正在识别通道数…</translation></message>
    <message><source>app.device.channel_count</source><translation>{count} 通道</translation></message>
    <message><source>app.device.wifi_power_notice</source><translation>16 通道需带扩展板上电。通道数在上电时确定，插拔扩展板后需断电重启。</translation></message>
    <message><source>error.device.rt_bci_unrecognized_stream</source><translation>无法识别数据流。请检查设备，或在高级设置中强制通道数后重试。</translation></message>
    <message><source>error.device.channel_count_adjusted</source><translation>检测到的通道数与强制值不同，已使用检测结果。</translation></message>
    <message><source>app.browser.display_channels</source><translation>波形显示通道</translation></message>
    <message><source>app.processing.global_reference</source><translation>全局重参考</translation></message>
    <message><source>app.processing.filter_scope</source><translation>滤波范围</translation></message>
    <message><source>app.processing.global_filter_scope_hint</source><translation>勾选后将本行滤波应用于全部通道。取消勾选即可恢复逐通道设置。</translation></message>
    <message><source>app.processing.all_channels</source><translation>全部通道</translation></message>
    <message><source>app.processing.checked_channels</source><translation>仅勾选通道</translation></message>
    <message><source>app.processing.scoped_bandpass</source><translation>带通滤波</translation></message>
    <message><source>app.processing.checked_scope_summary</source><translation>滤波范围：{count} 个勾选通道</translation></message>
    <message><source>app.processing.highpass</source><translation>高通</translation></message>
  <message><source>app.processing.lowpass</source><translation>低通</translation></message>
  <message><source>app.processing.channel_notch</source><translation>陷波</translation></message>
  <message><source>app.processing.max_multiple</source><translation>最高倍数</translation></message>
  <message><source>app.processing.channel_invalid</source><translation>频率须低于 {nyquist} Hz。高通和低通同时启用时，高通截止频率须低于低通截止频率。</translation></message>
  <message><source>app.processing.return_panel</source><translation>恢复停靠</translation></message>
  <message><source>app.resource.cpu</source><translation>CPU</translation></message>
  <message><source>app.resource.memory</source><translation>内存</translation></message>
  <message><source>app.resource.system_usage</source><translation>整机 CPU 和物理内存占用率，每秒更新。</translation></message>
</context>
</TS>
