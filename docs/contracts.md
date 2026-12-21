---
title: 基础契约
doc_type: process
status: active
owner: BoundFree
last_updated: 2026-11-06
---

# 基础契约

本文集中定义 BoundFree EEG Native 的版本源、IPC envelope、错误码和 i18n 约束。版本号等 JSON 数值为协议示例，实际产品版本读取根目录 `version.json`。

## Version Source

根目录 `version.json` 是唯一人工维护版本源。按交付阶段调整，日常提交不递增。CI 在临时检出中追加开发构建标识，并将相同版本传给 Native、冻结边车与安装包；`build-info.json` 保存基础版本、完整提交 SHA 和运行编号，不改变 IPC 协议。操作见 `release-sop.md`。

```json
{
  "schema_version": 1,
  "product_name": "BoundFree EEG",
  "version": "0.1.0-dev",
  "release_channel": "dev",
  "ipc_protocol_version": 1
}
```

字段含义：

| 字段 | 规则 |
| --- | --- |
| `schema_version` | `version.json` 自身结构版本，初始为 `1` |
| `product_name` | 程序显示名和安装包显示名 |
| `version` | 产品版本，遵循 SemVer |
| `release_channel` | 日常 `dev`、`beta`、`stable`；`alpha/rc` 仅保留旧脚本兼容 |
| `ipc_protocol_version` | 主程序与边车协议版本，独立于产品版本 |

运行时消费该文件：

- `bf_app --version` 输出产品版本。
- 主窗口显示产品版本。
- Python 边车 `--version` 和 `hello` 返回产品版本与 `ipc_protocol_version`。

## Pro 功能权益

Pro 功能使用独立的付费授权。现有基础激活行为保持不变。Pro 离线许可证沿用已有签名封装、设备绑定和到期校验，通过 `BF_PRO_LICENSE_PUBLIC_KEY_FILE` 构建时嵌入独立的验证公钥。构建未提供 Pro 公钥时，Pro 功能保持关闭。Pro 激活使用独立的 `license-pro.dat` 和 `.last_run_pro`。

已签名的 Pro 内容包含 `scope: "boundfree-eeg-pro-v1"` 和非空的 `features` 字符串数组。滤波导出要求其中含有 `export.filtered`，在原生导出控制器启动任务前检查，失败返回 `export.pro_required`。普通文件输出和内存中的处理后数据均使用此检查。边车的科研文件写入能力继续由原生端调用，IPC 协议无需变更。ICA 要求独立的 `analysis.ica` 权益。在加载 ICA 输入、开始拟合、开始连续投影和导出分离结果前检查，失败返回 `analysis.pro_required`。仅有 `export.filtered` 不会解锁 ICA。

生产授权的签发和销售流程独立管理。这里定义客户端集成契约，私钥和签发服务留在授权方控制的系统。

## IPC Envelope

控制消息使用 JSON envelope，传输统一使用长度前缀二进制帧。已实现 `hello/open/get_slice/close/export_markers_csv/record_open/record_write/record_event/record_close/export_segment/export_samples`。

请求 envelope：

```json
{
  "id": "request-1",
  "method": "hello",
  "params": {}
}
```

成功响应：

```json
{
  "id": "request-1",
  "ok": true,
  "result": {
    "product_version": "0.1.0-dev",
    "ipc_protocol_version": 1
  }
}
```

失败响应：

```json
{
  "id": "request-1",
  "ok": false,
  "error": {
    "code": "protocol.unknown_method",
    "params": {
      "method": "bad_method"
    },
    "retryable": false,
    "trace_id": "20260706-000001"
  }
}
```

帧格式：`u8 frame_type + u32le payload_length + payload`。

- `frame_type=1`：UTF-8 JSON。
- `frame_type=2`：原始二进制 payload。
- 单 payload 最大 `256 MiB`；未知类型、短帧、超限和元数据不匹配返回 `ipc.invalid_frame`。
- `id` 由主程序生成，响应必须原样返回。
- `method` 是稳定协议名，不参与本地化。
- `params` 只放结构化数据，不放用户可见完整句子。
- `ok=false` 时必须包含 `error.code`。
- `trace_id` 用于日志和售后定位，UI 默认不把它当正文文案。
- 浏览 payload 使用小端连续 C-order `float32`，形状为 `[n_channels, n_samples]`；旧响应缺省单位为 `uV`，扩展响应携带实际 `unit/channel_units`。
- `get_slice` 成功时先返回 JSON 元数据帧，再返回一个二进制数据帧。
- `record_write` 先发送 JSON 参数帧，再发送一个二进制数据帧。

M5 `export_markers_csv`：请求包含 `path` 和 `{time,label}[]`；写入 `{stem}_markers.csv`，列为 `time_s,label`。

M7 录制：

- `record_open`：`fs/ch_names/out_dir/meta/formats/max_queue_chunks`，返回 `handle/paths`。
- `record_write`：`handle/shape` 加二进制 chunk，返回 `accepted/backlog_chunks/samples_written/dropped_chunks/dropped_events`。
- `record_event`：事件时间是相对录制起点的非负秒值，事件与 EEG 数据进入同一边车写队列。
- `record_close`：停止接收并排空已接受数据，返回路径和最终统计。

M7 `export_segment`：请求包含 `src/t0/t1/path/markers`；标注筛选源区间 `[t0,t1]` 并减去 `t0`。成功返回路径、通道数、样本数和标注数。

`export_samples`：Native 处理后的片段写入接口，先发送 JSON 参数，再发送一个二进制数据帧。

- 参数为 `path/fs/ch_names/shape/dtype/unit/t0/t1/markers`；`dtype="float32-le"`、`unit` 为实际单位（旧调用默认 `uV`），payload 为通道优先的连续小端 float32。
- `shape` 为两个正整数，第一维必须与 `ch_names` 长度一致，payload 字节数必须为两维乘积的 4 倍；元数据与 payload 不匹配返回 `ipc.invalid_frame`。
- `fs` 必须为有限正数，CSV/EDF 样本必须有限；HDF5 支持 NaN 缺口及显式时间，时间范围满足 `0 <= t0 < t1`。格式与 `export_segment` 一致，支持 EDF/HDF5/CSV。
- `t0/t1/markers` 使用源文件时间坐标，写入时按同样规则筛选标注并减去 `t0`。成功响应与 `export_segment` 相同。
- Native 承担重参考、陷波及逐通道带通，边车只编码收到的样本，不重复实施 DSP。通道名使用处理后的输出名称；显隐、幅度缩放和绘图抽稀不进入导出数据。
- 该接口为增量新增方法，既有 envelope、帧格式及 `export_segment` 行为保持兼容，`ipc_protocol_version` 保持 `1`。处理后导出要求主程序与边车一同更新。

## Error Codes

错误码是协议契约。后端和边车只返回错误码与参数，UI 通过 i18n 映射为用户文案。

`contracts/error_codes.json` 是错误码注册表。新增、替换或调整错误码参数时，必须先更新该注册表，再同步 C++、Python 和 i18n 文案。

采集状态允许通过 `connectionPhase` 表示 `detecting`，此时尚无已识别通道，`totalChannels` 为 0；非阻塞提示使用 `warning`，不覆盖故障 `error`。RT-BCI 流识别失败返回 `device.rt_bci_unrecognized_stream`，附带诊断参数 `received_bytes` 和 `reason`；它们不进入本地化占位符。识别结果与后备配置不一致时返回通用提示 `device.channel_count_adjusted`。对应验证由 `rt_bci_decoder_test`、`acquisition_wifi_source_test` 和 `acquisition_ui_test` 覆盖。

命名规则：

- 使用小写英文、数字、下划线和点号。
- 采用命名空间：`protocol.*`、`ipc.*`、`sidecar.*`、`file.*`、`reader.*`、`license.*`、`analysis.*`、`record.*`、`export.*`、`internal.*`。
- 不把具体第三方异常类名暴露为错误码。
- 不删除已公开错误码；需要替代时新增错误码并保留旧码兼容期。

M1-A 初始错误码：

| 错误码 | 参数 | retryable | 用途 |
| --- | --- | --- | --- |
| `protocol.invalid_json` | 无 | `false` | 请求 JSON 无法解析 |
| `protocol.missing_field` | `field` | `false` | 请求缺少必填字段 |
| `protocol.unknown_method` | `method` | `false` | 未知 IPC method |
| `protocol.version_mismatch` | `expected`, `actual` | `false` | 主程序与边车 IPC 协议版本不一致 |
| `ipc.sidecar_start_failed` | `reason` | `true` | 主程序无法启动边车 |
| `ipc.sidecar_timeout` | `operation`, `timeout_ms` | `true` | 边车请求超时 |
| `ipc.sidecar_exited` | `exit_code` | `true` | 边车异常退出 |
| `sidecar.initialization_failed` | `reason` | `true` | 边车初始化失败 |
| `internal.unexpected` | `operation` | `false` | 未分类异常兜底 |

M1-B 扩展：

- 参数校验：`protocol.invalid_params`。
- 文件会话：`file.*`、`reader.*`。
- 授权骨架：`license.*`。

后续阶段按功能扩展：

- 具体读取器：`hdf5.*`、`csv.*`、`rhs.*`、`bbk.*`。
- 分析：`analysis.*`。
- 录制和导出：`record.*`、`export.*`。

M4 扩展：

- `analysis.invalid_input`：分析数据、采样率或窗口参数无效。
- `analysis.invalid_channel`：请求的分析通道不存在。
- `analysis.same_channel`：MSC 相干性必须选择两个不同通道。
- `analysis.failed`：未分类的 Native 分析失败。

M7 扩展：`ipc.invalid_frame`、`record.invalid_state`、`record.session_not_found`、`record.open_failed`、`record.invalid_chunk`、`record.writer_failed`、`record.close_timeout`、`export.invalid_range`、`export.unsupported_format`、`export.busy`、`export.failed`。

## i18n Contract

i18n 采用 Qt6 Linguist `.ts/.qm` 双轨制：

- `.ts` 仅为翻译源文件（开发期维护、静态检查、lrelease 输入），**不作为运行时资产**，不进入发布包。
- `.qm` 是唯一运行时翻译资产，由 CMake `qt_add_lrelease` 在构建期从 `.ts` 编译，`cmake --install` 安装到 `i18n/`。运行时缺失 `.qm` 即失败，**不回退 `.ts`**。

正式用户菜单提供四种语言（此处 stable locale 是语言集合名称，不表示产品已发布 stable）：

- `zh_CN`
- `en_US`
- `ja_JP`
- `zh_TW`

仅测试用、不进 stable 用户菜单、不进发布包但保留 `.ts` 源以供构建：

- `pseudo`

构建期对 `zh_CN`、`en_US`、`ja_JP`、`zh_TW`、`pseudo` 执行 lrelease 产出 `.qm`；安装时仅包含四种正式语言，pseudo 留在构建目录测试。

资源查找顺序（`.qm` 必须命中其一，缺失即失败）：

1. `$BF_RESOURCE_ROOT/i18n/bf_app_<locale>.qm`
2. `<应用可执行目录>/i18n/bf_app_<locale>.qm`（发布布局：stage 根即应用目录）
3. `<repoRoot>/native/i18n/bf_app_<locale>.qm`（保留的兼容候选路径；当前 CMake 输出到构建目录的 `i18n/`，通常由应用目录候选命中）
4. `<repoRoot>/i18n/bf_app_<locale>.qm`（向后兼容布局）

Qt 基础翻译（`qtbase_*.qm`）按同一顺序可用即安装，缺失不视为错误；发布包随附 `qtbase_zh_CN.qm`（强制）、`qtbase_ja.qm`（强制，Qt6 仅提供 language-only `qtbase_ja.qm`，发布重命名为 `qtbase_ja_JP.qm` 以匹配运行时按 `<locale>` 查找路径）与 `qtbase_en.qm`（按存在复制，en_US 运行通常无需 translator）。

应用翻译 context 固定为 `app`；`I18nService::text(key, params)` 对该 context 调用 `QTranslator::translate`，缺失 key 返回 key 本身，并对 `params` 做 `{name}` 占位符替换。

启动优先级（不持久化的解析，仅决定本次运行语言）：

1. CLI 覆盖（`--language`，仅作用于本次运行，不写 QSettings）
2. 已保存设置（仅当属 stable locale 才采纳）
3. `QLocale::system()` 对 stable 集合的最佳匹配
4. 兜底 `zh_CN`

持久化语义：

- CLI 覆盖不持久化。
- 用户菜单切换语言经 `setLocale` 持久化到 QSettings（仅 stable locale 可写入）。
- `loadLocale` 为非持久化加载（CLI、启动初始化、测试、pseudo），不写 QSettings。

规则：

- 默认语言为 `zh_CN`。
- 常驻控件必须支持 `retranslateUi()`，并在 `languageChanged` 信号下重译。
- 错误文案 key 使用 `error.<code>`，例如 `error.protocol.unknown_method`。
- 翻译占位符必须与错误码参数一致。
- 不翻译通道名、文件路径、用户标注、实验备注、CSV/HDF5/EDF schema、IPC method、内部枚举。
- 边车和后端不得返回用户可见完整句子。

## Static Checks

现有静态检查覆盖：

- 翻译 key 完整性。
- 翻译占位符一致性。
- 错误码均有 `error.<code>` 文案。
- UI 代码不新增硬编码中文。
- 翻译资源不包含文件扩展名、schema 字段、IPC method 这类不可翻译内容。

## 回放视窗与读片缓存

阶段 2B 起，静态切片范围和播放显示范围分离：

- UI 时间窗仍为 1–120 秒。内部预取读取当前窗口加 2–8 秒前瞻，单请求上限 128 秒；不改变 get_slice 协议或单位。
- WaveformWidget 的 setTimeRange/clearTimeRange 只改变可见时间范围，setSlice 更新数据缓存且不清除视窗。采样时间为 t0 + i/fs，t1 是右开边界。
- 播放采用前向窗口 [position, position+window]，末段起点钳制到 duration-window；光标仍表示真实播放位置。暂停保留该视窗，暂停后定位使用返回的静态切片范围。
- 每个 FileOpenController 只有一个在途操作与一个可覆盖 pending 请求。同文件复用 handle，显式重开和换文件关闭旧 handle；结果由 generation 隔离。
- 数据不足覆盖下一视窗时冻结时间推进并暂停从属视频；补齐后按原播放意图续播，不累计等待时间后补跳。读取失败或预取结果不足覆盖时停止播放。
- 波形每帧只平移视窗，收到新缓存才处理数据；播放分析至少间隔 500ms，输入裁剪为实际可见样本。保持现有离线零相位滤波方式，尚未切换到有状态实时滤波。
- 缓存按整块覆盖，不累积历史块；上限是时间范围，不是固定字节预算。高采样率/多通道的实际桌面性能需单独验收。

## 波形幅值与逐通道参数

波形区提供“原始波形 / 处理后波形”选择，默认处理后；选择同时决定波形与频谱分析的输入。原始模式跳过重参考与滤波，保留处理设置，原始通道名称和通道数随之恢复。处理模式继续使用离线零相位处理链。原始模式下逐通道带通编辑区禁用，避免将源通道索引误用于双极等参考输出。

导出对话框集中设置区间和数据来源，默认范围为当前可见区间、默认来源跟随波形；用户可以独立更改导出来源。打开对话框时捕获处理参数和当前缓存范围。处理后导出在工作线程读取、处理、写入；区间位于捕获缓存中时，先处理整个缓存上下文再裁剪，以对齐所显示的滤波结果，否则以用户选择的片段作为滤波上下文。时间到样本的换算遵循读取器的 ties-to-even 舍入。

处理后导出暂使用单切片和单二进制 payload，仍受 `256 MiB` 单帧上限约束，尚非任意长度的流式整文件滤波导出。直接使用原始导出不启用新的 Native 处理路径。EDF 继续遵循原有量化与记录填充规则。

自动幅值是显示变换，不修改样本或分析输入。范围取当前可见时间窗中的有限值，各通道独立；手动模式仍使用统一 µV 半幅。通道纵向滚动不改变时间窗口和标注时间。

逐通道带通覆盖 map 缺项表示继承全局，`enabled=false` 表示显式关闭。覆盖按参考后的输出索引应用，双极输出 i 对应源 i 减源 i+1。切换参考保留覆盖，新文件清除覆盖与未提交草稿；全局设置保留。逐行非法输入不写入处理状态，必须修正或明确取消。

陷波（含谐波）和带通共享滤波范围，可选择全部输出通道或显式勾选输出通道。仅勾选模式下，空集合跳过滤波，未勾选的通道也跳过逐通道带通覆盖。重参考仍在滤波之前作用于全局。滤波选择与波形显示显隐独立，切换来源或进出双极参考时清除勾选。离线处理、因果处理和处理后片段导出使用相同范围。

## Offline EEG / EOG Analysis I/O

新增方法通过 `hello.result.analysis_capabilities` 协商，能力为
`source-f64-v1`、`bundle-f64-v1`。属于协议 v1 的增量方法，原有
`get_slice/export_samples/record_write` 的 float32 帧语义不变；未声明能力的边车不得调用。
边车只做文件 I/O、数值回读与来源验证，分离算法和人工标签决策在 Native。

### Source snapshots

- `analysis_source_open {path,csv_unit?}` 返回独立 `handle`、绝对 `path`、`fs`、`n_samples`、
  `n_channels`、`duration`、`ch_names`、稳定索引字符串 `channel_ids`、
  `fingerprint:{sha256,size,mtime_ns}`、`format`、`unit:"uV"`、`hardware`、`time_axis`。
  硬件参考、上下带宽和陷波未知值为 JSON `null`，不得假装未滤波。
- `analysis_source_read {handle,first_sample,n_samples,channel_ids}`：整数半开区间
  `[first_sample,first_sample+n_samples)`，通道 ID 必须唯一、有效、最多 40 路，返回顺序与请求一致。
  JSON 包含 `shape:[C,N]`、`dtype:"float64-le"`、`unit:"uV"`、`fs`、
  `first_sample`、`channel_ids`、`fingerprint`、`payload_bytes`，随后一个连续小端
  C-order float64 二进制帧。分配前检查 `C*N*8 <= 256 MiB`；所有样本必须有限。
- `analysis_source_close {handle}` 释放专用来源，不影响浏览会话。

本次专用读取支持传统单文件、附头 RHD/RHS，使用 Neo 0.14.5 RawIO memmap 的
amplifier stream `0`。时间戳分块检查，允许 32 位回绕，拒绝不连续；不走
Neo `read_block` 或旧 Intan reader 的整文件缓存。读取及写出前后重新计算文件
SHA-256，不能只依赖 mtime；哈希顺序扫描有 I/O 耗时，数组内存保持有界。

同时支持明确的 HDF5 `eeg[C,N]` 数据集：必须提供显式 `fs`、`unit`、`ch_names`，
单位可为 `uV/µV/μV/mV/V` 并统一成 µV。其规则轴由 schema 的 fs 声明，
`time_axis:"regular-by-schema"`；不声称已经验证不存在的逐样本时间戳。
虚拟、外部链接、外部存储及另带时间戳轴的数据集拒绝进入此路径。
CSV 支持 UTF-8（可带 BOM）的标准 `time_s,<channel>...` 表，时间列必须首列、
从 **0 秒**开始、严格递增且均匀采样，至少两点，fs 由前两点推导并验证全轴。
不接受非零起点、不规则间隔、缺口、标注表、非有限信号或重复通道名；
全文件顺序验证 metadata，但不缓存整表，读取只分配请求片段，通道顺序保持一致。

CSV 单位必须由各列后缀声明（例如 `Cz[uV]`、`EOG[mV]`，可以混合），
或由 `analysis_source_open.csv_unit` 显式指定 `uV/mV/V`。无后缀且未指定时返回
`analysis.unknown_unit {unit:"unknown"}`，UI 提供一次单位确认后重试。
既有 Community CSV 导出没有可区分的来源/单位声明，因此也走此确认，不能凭
`time_s` 列名猜为 µV。单位后缀有声明时优先，未知声明不被全局确认覆盖。
返回 `csv_unit`、`input_units`、`input_unit_explicit_by_user`，Native 保留到清单，
重新读取同一输入应原样传回 csv_unit。

EDF/连续 EDF+ 使用 pyedflib 逐通道 `readSignal(start,n,digital=False)`，
保留 float64 校准值并按物理单位换算成 µV；拒绝未知单位、通道采样率不同、
样本数不一致、无效校准、EDF+D（头保留区的非连续标记）。
`time_axis:"continuous-edf-records"` 表示格式声明的连续记录时间轴，不声称修复
或独立审计不符合 EDF+C 声明的异常 TAL 时间注释。硬件预滤波原文保存在
`hardware.prefilter_text`，未解析带宽/参考仍为 null。
其他格式返回 `analysis.unsupported_source`；通用浏览支持列表不变。

### Verified result bundles

`analysis_bundle_write` 请求先发送 JSON，随后一个二进制帧：

- `path` 为尚不存在的新目录，父目录必须存在；绝不覆盖已有目录或源文件。
- `fs` 为有限正数，`t0` 为相对源文件起点的非负秒值，`ch_names` 为观测通道名称。
- `shape:[7,C,N]`，`2 <= C <= 32`、`1 <= N <= 60000`、总 payload <=256 MiB。
  `dtype:"float64-le"`、`unit:"uV"`。
- 七组按 `original/analysis/eeg/eog/emg/unresolved/residual` 顺序连续排列，
  每组为通道优先数组。均值不重复加入贡献组。
- `manifest` 必须包含 `mean:[C]` 和 `source:{path,fingerprint}`，其余算法设置、
  人工标签、软件版本、通道与样本映射、白化/混合矩阵和评分由 Native 写入并保留。
- `stage_only:true` 是 Native 默认调用方式，完成编码、回读和来源验证后返回
  `token/staged:true/temporary_path/path/files/readback_error_uV`，此时正式目录不存在。
- `analysis_bundle_publish {token}` 在协调器确认当前任务仍有效后发布；再次检查来源，
  使用原子且不替换已有目标的目录重命名，返回 `published:true/staged:false/path/files`。
- `analysis_bundle_discard {token}` 丢弃暂存；stdio EOF/正常退出会清理进程内暂存。
  可选 `cancel_path` 为 Native 创建的内部控制文件路径（不含科研数据）。
  边车在写出/回读每 256 行、每组边界和发布前检查其是否存在；存在时返回
  `analysis.cancelled` 并清理暂存。Native 标记旧代无效、创建控制文件并继续排空响应，
  正常取消不杀进程，也不留下隐藏暂存。发布开始后协调器禁止取消，避免已提交结果被误报取消。
  强制终止进程可能留下 `.boundfree-analysis-*` 隐藏临时目录，**不会发布为正式结果目录**；不能把
  杀进程视作跨进程事务的确认。若未请求 `stage_only`，写出会直接发布，限内部工具使用。

CSV 固定 `time_s` 第一列，再按观测通道顺序输出，使用 locale 无关 `.17g` 精度。
八个文件为七个 `*_uV.csv` 和 `analysis.json`。边车写入同父目录临时目录、fsync、
逐值回读检查 float64 无损，并验证
`analysis = mean + eeg + eog + emg + unresolved + residual` 最大误差 <=`1e-6 µV`。
清单 schema 为 `boundfree.community.offline-eeg.v1`，不冒充 Pro 清单的字段兼容性；
清单记录七个 CSV 的 SHA-256 和字节数，响应另提供 JSON 自身哈希。

新增错误码全部 `retryable:false`：

| code | params |
| --- | --- |
| `analysis.invalid_request` | `field,reason` |
| `analysis.source_invalid` | `path,reason` |
| `analysis.unsupported_source` | `path,reason` |
| `analysis.source_changed` | `path` |
| `analysis.unknown_unit` | `unit` |
| `analysis.discontinuous_time` | `path` |
| `analysis.resource_limit` | `bytes,limit_bytes` |
| `analysis.handle_not_found` | `handle` |
| `analysis.export_failed` | `path,reason` |
| `analysis.reconstruction_failed` | `error_uV` |
| `analysis.destination_exists` | `path` |

Intan 读取在浮点缩放前按原始 ADC 整数 dtype 的 min/max 统计轨值，
所选区间每通道 rail 样本数大于 `n_samples//1000`（0.1%）返回
`analysis.adc_saturation {channel_id,rail_samples,n_samples}`。可接受的低比例及零比例
通过 `analysis_source_read.result.saturation` 报告：阈值和每通道计数、比例、
原始 dtype/轨值、由真实 gain/offset 换算的 `rails_uV`；非 Intan 输入该字段为 null。
硬件带宽仅作来源事实展示，软件重建不宣称恢复硬件已滤除的低频。

Native 数值流程增量错误码（全部无参数、不可重试）：
`analysis.invalid_range`、`analysis.missing_context`、`analysis.input_too_large`、
`analysis.flat_channel`、`analysis.low_rank`、`analysis.not_converged`、
`analysis.non_finite`、`analysis.cancelled`。重建误差使用已有
`analysis.reconstruction_failed {error_uV}`。


## 采集目录的只读文件回放

`open` 可读取已 finalized 的 `boundfree.capture.v1` 目录、其 `manifest.json` 或 `signals.h5`，普通 HDF5 的根 `eeg[C,N]` 读取契约保持兼容。可选 `capture_stream` 为 `<session_uuid>/<stream_id>`，缺省选首个非空流；每次仅打开一个流，不能将跨时钟流合并为统一 EEG。

`open.result` 对采集记录附加 `channel_units` 和 `capture`。后者含 schema、status、stream_key、streams（key/name/fs/channels/samples）、original_dtype、record_start_sample_index（十进制字符串）、gap_records、unknown_gap、clock_source、simulated、sample_index_source、time_basis 和 read_only。单位由每个通道标定给出，混合单位时聚合 unit 为 mixed。duration 是末块相对录制起点的样本时间跨度，可大于 n_samples/fs；n_samples 仍为实际存储样本数。

`get_slice.result` 可附加 `channel_units` 和公共 `sample_times`（秒，长度等于 payload 单通道点数、有限非递减），Native 将其展开到各通道。已知块间样本序号缺口使用 NaN 断线与显式坐标；未知位置事件仅保留元数据，不能合成补零或精确丢样。大整数样本原点先做整数差，再转换相对时间，避免超过 2⁵³ 后起点丢精度。

显示数据依旧经现有 float32 EEG IPC；源文件保留原始类型，不进行文件转换或写回。Native 捕获回放进入共享处理/分析/导出，单位随通道传递，不将 count 当作 µV。`capture.read_only` 只表示禁止修改原始记录，不作为禁用工具的依据。旧文件响应不增加这些可选字段，IPC 版本不变。错误码见 contracts/error_codes.json 的 reader.capture_*。

## 共享信号窗口与派生数据（增量字段）

`open.result.signal_metadata` 可携带来源信息，Native 合并为 `WaveformSlice.metadata`；capture 仍使用既有 `capture` 元数据。共享窗口携带 `channelIds/sourceId/streamId/simulated`、逐通道单位、采样率与可选显式 `sample_times`，数值为 float32 浏览投影。V/mV 投影归一到 uV，其他单位不变；原始 typed 存储独立。绘图包络标记 `displayOnly`，处理器拒绝将包络当作等间隔信号。

`export_samples` 增量接受 `channel_units`（长度匹配通道）、`sample_times`（长度匹配样本）和 `provenance` 对象。HDF5 保存 `eeg`、可选 `sample_times` 和单位/来源属性；时间按选区起点重基准。CSV 单独保存 `<path>.meta.json` 的单位与来源，读取器有界读取此元数据；无配套文件仍按旧 uV 默认处理。`record_open.meta` 也可携带 `signal_unit/channel_units/provenance`，不改变旧 float32 写入帧。

分析请求携带 `unit/sourceId/streamId/sourceContext`，计算使用完整连续片段，显示功率/PSD 按实际单位的平方标注。只有 PSD 结果填充 `AnalysisResult.bandPowers`（顺序与频段定义一致），其余分析类型的该字段为空；趋势结果的分段频段功率仍在 `BandTrendResult.powers`，两处不要混用。混合单位参考、无效滤波参数、无有效连续片段或超预算分别返回 `signal.*` 条件错误，来源类型不参与工具禁用。连续因果与窗口零相位为不同执行模式，不承诺跨模式数值相同；相同输入与模式跨来源结果应一致。

浏览选区分离快照使用同一 HDF5 派生接口，保留来源、模拟标记和原始选区坐标；其输入精度为 float32 投影。专用分离原文件读取的 float64 能力、指纹和导出验证保持原契约。相同非电压单位的 count/1/degC/A/mA/Pa/kPa 可进入通用分离计算，结果保留原单位；混合单位被拒绝，工具不会将其改名为 uV。

## ICA 输入快照

`AcquisitionController::requestRawSignalWindow(requestId, stream, seconds)` 从当前捕获上下文异步读取完整原始窗口，独立于浏览处理状态、因果滤波器状态和录制订阅。原样返回请求编号，窗口包含采样率、逐通道单位/身份、来源、流、模拟属性、样本时间与缺口；显式指定不存在的流返回错误，不回退至其他流。返回前检查捕获 ID 与 generation；上层在快照写入完成后再次检查设备来源，浏览换源用请求代际丢弃过期结果。

ICA 输入适配从共同窗口中选择至少 5 秒的最长共同连续片段（等长选较新），保留原始单位；禁止绘图包络或跨缺口插值进入拟合。设备历史上限仍为 10 秒/32 MiB，文件已加载窗口最多取 120 秒。兼容单位与低采样率条件不因来源改变。

快照通过现有 `export_samples` 写为临时 HDF5，再进入 `analysis_source_open/read`、C++ 分离和既有 float64 八文件导出流程；IPC 版本保持 1。`source.signal_provenance` 包含 `source_id/source_name/stream_id/channel_ids/channel_units/simulated/source_start_seconds/source_end_seconds/input_precision/signal_metadata`，其中 `input_precision=float32_projection` 明确输入精度。快照局部时间从 0 开始，来源时间按声明采样率，不能解释为硬件同步证明。原文件专用 float64 入口保持独立。

## 设备固定模型连续 ICA

`LiveIcaController` 独立请求设备完整原始窗口，不复用浏览暂停缓存或处理后信号。启动要求人工确认现有模型、同一个 `capture_id/generation`、相同流、通道身份/顺序/单位和采样率；设备与建模输出同为250或500Hz，`notch_hz=0`。因此建模和连续应用均不做输出重采样或陷波，不把离线零相位结果与实时因果滤波混用。拟合副本上的既有1Hz高通不改变实际投影输入。

解混列先按 `observation_channel_ids` 匹配模型 `source.channel_ids`（分析文件内部列ID），再映射到 `source.signal_provenance.channel_ids`（原设备ID）；禁止按通道名称或字面相等的文件/设备ID猜测。完整来源和布局校验通过后，以固定 `sources=W*(raw-mean)` 计算成分，按当前人工标签投影 `group=A_group*sources_group`，残差使 `raw=mean+各组+residual`。矩阵、均值、建模数组和来源指纹不被连续帧改写，标签更新不重新拟合。

每次最多10秒窗口，在后台保留一个当前请求/投影任务，约200ms调度，处理较慢时不排队累积旧窗口。断流、重连/配置代际变化、来源/布局不符或样本坐标超过2.5秒不再前进时结束连续显示；请求编号与代际拒绝停止后的迟到帧。缺口保留NaN，绘图断线，频谱只取最长连续区间（同长时取靠后的一段，不足4个样本时不显示），不填零或跨缺口处理，频率截到显示上限与 fs/2 的较小值。实际单位和输入float32投影精度保持不变；图中输入副本减去建模均值以便比较零均值贡献，原始数据与录制不变。

连续帧只更新显示，不进入原始录制，不覆盖离线八文件导出。停止显示恢复原建模结果；连续结果整段导出、跨会话模型持久化和自动自适应拟合尚未实现。IPC协议、边车文件契约与产品版本均保持不变。

重复取样只有在来源 ID、流、原通道身份/单位及采样率全部一致时恢复用途与输出率/陷波设置；新输入始终清除结果、标签、确认和旧导出状态。失败取样不覆盖旧输入，临时快照不作为长期项目存储。


## 浏览器逐通道滤波

滤波参数使用重参考后的输出通道索引。高通、低通和陷波基频分别用 0 表示关闭。两个截止频率均非零时采用原有带通滤波，高通截止频率须低于低通截止频率。陷波应用基频及不超过指定最高倍数的整数倍频率，最高倍数可设为 1–50，只纳入严格低于奈奎斯特频率的频点。更换数据源或数据流时清除逐通道参数。
