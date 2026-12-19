# Magniber `.cigoues` 静态分析与恢复可行性研究

对 2022-05-19 被加密的三份 `.cigoues` 文件（Kontakt 官方手册 PDF）的只读核验，以及一枚同月 Magniber 样本的纯静态逆向、PRNG 对照与密钥恢复路径评估。

> **结论先行**：在不知道攻击者 RSA-2048 私钥或每文件原始 AES key/IV 的情况下，这三份 `.cigoues` 文件**没有可行的解密办法**。已知官方 PDF 只能验证候选密钥，不能反推密钥；177 把公开泄露的 RSA 私钥均不匹配；截至 2026-12-19 未发现支持该批文件的可用公开解密工具。

本项目**从未运行、加载、调试或模拟执行任何恶意样本**。所有分析只涉及静态读取、哈希、字节变换、反汇编/反编译，以及在干净 Python 进程中调用微软系统 API 作对照。

---

## 研究范围与证据边界

| 对象 | 已知信息 | 在本研究中的角色 |
| --- | --- | --- |
| 三份 `.cigoues` 密文 | 大小 4,771,456 / 6,149,120 / 1,081,552 字节；SHA-256 见 [`evidence/verification.json`](evidence/verification.json) | 核验结构、填充、熵和跨文件复用；原件不随仓库分发 |
| 三份 Kontakt 官方 PDF | 从出版社重新下载；大小 4,771,184 / 6,148,858 / 1,081,282 字节 | 已知原文验证 oracle 与长度对照；不随仓库分发 |
| 同月样本载荷 DLL | SHA-256 `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358`；2022-05-11；原文件名 `Binaryltamwpuw3rs8k.dll` | 静态逆向还原加密与密钥生成流程；样本不随仓库分发 |
| 样本内置 RSA-2048 公钥 | `e = 65537`；模数见 [`evidence/stage1_rsa_pubkey.json`](evidence/stage1_rsa_pubkey.json) | 用于说明末尾 256 字节的封装方式 |
| NTT 公开泄露私钥 | 177 个 `.der` 文件，对应 2023 年批次 | 逐个做 RSA 解封与结构检查；私钥不随仓库分发，仅公开模数清单 |

**关键边界**：受害者对应的确切 `.cigoues` 样本未取得。上述同月样本（2022-05-11，硬编码后缀 `gdecwhw`、互斥体 `b5x8202hy1`）只证明共享的加密设计，不能证明受害机器上的样本与它逐字节相同。因此，“受害者文件使用同一套每文件独立 key/IV 的 AES-128-CBC + RSA-2048 封装流程”属于基于同月共享核心的合理推断，而不是逐字节证明；详见 [`docs/static-analysis.md`](docs/static-analysis.md) 的“局限性与未决问题”。

---

## 关键发现

1. **密文符合“PKCS#7 填充 + 256 字节尾部”结构。** 三份密文的额外字节分别为 272 / 262 / 270，恰好等于 PKCS#7 填充（16 / 6 / 14 字节）+ 256 字节；密文中没有 `%PDF-`、`startxref`、`%%EOF`、`endstream`，且与对应官方 PDF 在任意偏移都不存在连续 16 字节相同片段。
2. **密码结构测量与 CBC 高熵密文一致。** 正文按 16 字节对齐且熵约 7.9998 bit/B；未观察到 ECB 块碰撞、弱流密码周期或跨文件密钥流/IV/trailer 复用。
3. **同月样本静态还原的加密流程：** 外层 DLL 导出 `tptp4b6571` 经链式 XOR 解出 45,620 字节的 x64 核心；核心解析 10 个 ROR13 API 哈希，每文件独立生成 16 字节 key 与 16 字节 IV，使用 CryptoAPI `CryptEncrypt` 以 AES-128-CBC（1 MiB 分块、PKCS#7）加密，再用内置 RSA-2048 公钥封装 `key ‖ IV`，把 256 字节结果追加到文件末尾。
4. **不能按加密时间枚举 key/IV。** 样本调用的是 `ntdll!RtlRandomEx`，不是纯 LCG 的 `RtlUniform`。本机 Windows 10 19045 反编译显示 `RtlRandomEx` 依赖 128 项进程全局状态表、`RtlpRandomExAuxVarY`、进程/GS Cookie，并混合 `RDRAND`；干净进程实测也证明其返回值不是种子的纯函数。
5. **公开泄露的 177 把私钥全部不匹配。** 对三份 256 字节尾部尝试了 1,061 次 RSA 运算与 PKCS#1 v1.5 type 2 结构检查，0 次命中；样本内置 RSA 模数也不在这 177 个模数中。
6. **已知官方 PDF 只能当验证器。** 可用候选 key 核验末块 PKCS#7 填充与已知明文块，并在确认 key 后反推首块 IV；但它不能从 AES-128 的 `2^128` 密钥空间中推出 key，也不能用一份文件的原文/密文解出另一份。

---

## 文档、脚本与证据

| 路径 | 内容 |
| --- | --- |
| [`docs/case-verification.md`](docs/case-verification.md) | 面向受害者的案例核验、官方 PDF 下载来源、公开工具适用范围、恢复建议与静态分析摘要 |
| [`docs/static-analysis.md`](docs/static-analysis.md) | 完整技术记录：密文测量、同月样本逆向、API 哈希、密钥生成、PRNG 实测、RSA 测试、脚本用法、IOC 与局限 |
| [`docs/public-research.md`](docs/public-research.md) | Magniber v3（2021–2023 shellcode 世代）公开资料调研与证据分级 |
| [`scripts/`](scripts/) | 13 个 Python 脚本：核验、密文统计、链式 XOR 解码、API 哈希映射、RSA 测试、AES 验证器、干净进程探针等 |
| [`evidence/verification.json`](evidence/verification.json) | 三份密文与官方 PDF 的大小、SHA-256、PDF 标记、额外字节与 16 字节共享检查 |
| [`evidence/structure-analysis.json`](evidence/structure-analysis.json) | 密文填充、熵、ECB 碰撞、滞后周期与跨文件比较 |
| [`evidence/stage1_rsa_pubkey.json`](evidence/stage1_rsa_pubkey.json) | 从同月样本提取的 RSA-2048 公钥（`n`, `e`） |
| [`evidence/ntt-keys-moduli.json`](evidence/ntt-keys-moduli.json) | 177 个公开泄露私钥的模数列表（**不含私钥**） |
| [`evidence/ida/`](evidence/ida/) | 筛选后的反汇编/反编译摘录、API 映射与哈希清单 |
| [`evidence/probes/`](evidence/probes/) | 干净进程 `RtlRandomEx` 与 `KUSER_SHARED_DATA` 探针输出（UTF-8） |
| [`data/README.md`](data/README.md) | 本地数据目录布局与输入文件放置说明 |

### 明确不随仓库分发的内容

- 三份受害者 `.cigoues` 原件、解密输出以及任何可能含个人内容的文件。
- 三份 Kontakt 官方 PDF（版权材料；请从出版社获取）。
- MalwareBazaar 样本归档、解压后的恶意 DLL、解码得到的 `decoded_stage1.bin` / `stage1_preblob.bin` 及任何可执行载荷。
- IDA 数据库（`*.id0/.id1/.id2/.nam/.til`）与本机 `ntdll.dll` 副本。
- 公开泄露的 177 个 `.der` RSA 私钥文件（脚本可按需下载到本地，但被 `.gitignore` 排除）。
- `MB_API_KEY` 或任何本地凭据。

---

## 快速开始

### 环境要求

- Python 3.10 或更新版本（脚本使用 `X | None` 等类型语法）。
- 核验、统计、解码与 RSA 测试脚本只需要 Python 标准库。
- `verify_key.py` 与三个探针脚本仅支持 **Windows**：前者使用系统 CNG `bcrypt.dll`，后者调用 `ntdll.dll` 或读取 `KUSER_SHARED_DATA`。
- 可选：7-Zip（解压样本归档）、IDA Pro（自行复核反汇编；仓库只包含文本摘录）。

### 1. 准备本地输入

仓库中只有 [`data/README.md`](data/README.md)，不包含实际输入。按以下布局自行创建本地目录（均已被 `.gitignore` 排除）：

```text
data/
├─ samples/   # 三份 .cigoues 文件，保持原文件名
├─ pdfs/      # 从 Best Service 下载的三份官方 PDF，保持原文件名
├─ malware/   # 可选的同月样本载荷 .bin、解码产物与本地 IDA 数据库
├─ ntt-keys/  # 可选的公开泄露 .der 私钥（可由脚本自动下载）
└─ work/      # 脚本输出、JSON、临时文件
```

三份密文与三份官方 PDF 的文件名对应关系、官方下载链接见 [`docs/case-verification.md`](docs/case-verification.md)。

如需重跑样本静态分析，可在设置环境变量 `MB_API_KEY` 后通过 `scripts/mb_query.py` 下载样本归档（密钥只从环境变量读取，不写入文件）；用 7-Zip 手动解压，将载荷命名为 `data/malware/magniber_payload_14dbcc8f.bin`。**不要运行、双击、加载或调试该载荷。**

### 2. 运行只读核验

以下为 Windows PowerShell 示例，均从仓库根目录运行：

```powershell
# 密文与官方 PDF 的基础核验
python -B -X utf8 .\scripts\verify_manuals.py --json .\data\work\verification.json

# 密文结构统计
python -B -X utf8 .\scripts\analyze_ciphertext.py --json .\data\work\structure-analysis.json

# 干净进程中的微软 API 对照（仅 Windows）
python -B -X utf8 .\scripts\verify_key.py selftest
python -B -X utf8 .\scripts\probe_rtlrandom.py
python -B -X utf8 .\scripts\probe_kuser.py
python -B -X utf8 .\scripts\probe_fresh_process.py

# 用公开泄露的 RSA 私钥尝试解封尾部（首次会自动下载到 data/ntt-keys）
python -B -X utf8 .\scripts\try_leaked_keys.py --save-moduli .\data\work\ntt-keys-moduli.json
```

### 3. 可选：样本解码与 API 映射

仅在已按上文把同月载荷放到 `data/malware/magniber_payload_14dbcc8f.bin` 后运行（纯字节变换，不执行载荷）：

```powershell
python -B -X utf8 .\scripts\decode_stage1.py
python -B -X utf8 .\scripts\inspect_stage1_blobs.py
python -B -X utf8 .\scripts\api_hash_map.py --out .\data\work\stage1_api_map.txt
python -B -X utf8 .\scripts\dotnet_static.py .\data\malware\magniber_payload_14dbcc8f.bin
```

`api_hash_map.py` 默认读取当前 Windows 的 `%SystemRoot%\System32`，可用 `--system32` 指定其他目录。完整脚本表与 `verify_key.py` 的用法见 [`docs/static-analysis.md`](docs/static-analysis.md#12-工具与脚本说明)。

---

## 安全声明与负责任使用

- **不要执行样本。** `data/malware/` 下的载荷是恶意软件。只能在隔离环境（如无网络的专用虚拟机或分析主机）中做静态检查，切勿双击、用 `rundll32`/`regsvr32`/`powershell` 加载，或通过 `ctypes`、`.NET` 反射等方式载入。
- **保护受害者隐私。** 不要向本仓库提交或公开上传 `.cigoues` 原件、官方 PDF、个人批注或任何含身份信息的文件。`MB_API_KEY` 只能通过环境变量注入，绝不能写进脚本、文档或提交历史。
- **脚本行为透明。** 核验、统计、解码、API 映射和 RSA 测试只读取本地文件并做字节/数学运算（`mb_query.py` 与 `try_leaked_keys.py --fetch` 会联网访问 MalwareBazaar / GitHub，且需主动运行）；`verify_key.py decrypt` 仅在显式给出 `--out` 时写出新文件，并拒绝覆盖已有路径。
- **不保证恢复。** 本仓库不提供解密服务或密钥。若发现新的构建证据、私钥泄露或公开恢复工具，请先独立核验来源再用于副本文件。

---

## 局限与未决问题

- **样本构建不完全对应**：代码级逆向来自 2022-05-11 的 `gdecwhw` 样本；没有取得硬编码 `.cigoues` 的同一构建。若不同构建改过密钥生成/公钥，具体细节可能不同；目前没有证据表明存在更弱、可枚举的实现。
- **官方 PDF 版本不确定性**：重新下载的 PDF 与 2022-05-19 加密前原件是否逐字节一致无法证明。这影响用已知原文严格确认候选 key，但不影响长度、填充与结构核验。
- **系统版本差异**：PRNG 反编译与探针结果来自本机 Windows 10 19045（build `0x4A65`）。样本调用 `RtlRandomEx` 是静态事实，跨 Windows 版本的具体常量可能不同，但“只靠 tick 枚举 key/IV”没有依据。
- **`stage1_preblob.bin` 未归类**：3,621 字节高熵数据，不在已还原的密钥/加密路径上，不影响最终结论。
- **公开工具与密钥的时效性**：工具检索截至 2026-12-19；公开泄露的 177 把私钥属于 2023 年批次，不覆盖 2022-05。未来如有新泄露或新工具，结论需要重新评估。

---

## 许可证与引用

- `scripts/` 下的原创代码采用 MIT License；原创文档与整理后的证据说明采用 CC BY 4.0。详见 [`LICENSE`](LICENSE)。
- 第三方名称、商标（如 Magniber、Kontakt、Best Service、Windows 等）归各自权利人所有；反汇编/反编译摘录来自对系统 DLL 或样本的静态分析，仅用于安全研究与可复核性，不表示对其原始代码的再授权。
- 引用本仓库时，请注明项目名、研究日期（2026-12-19）及具体使用的文档/证据路径，并同时保留上述边界说明。
