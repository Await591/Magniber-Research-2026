# Magniber `.cigoues` 静态分析、样本核验与密钥恢复研究

> 返回 [项目首页](../README.md) · 案例核验与恢复说明见 [`case-verification.md`](case-verification.md) · 公开资料调研见 [`public-research.md`](public-research.md)。
>
> 研究对象：2022-05-19 被加密、扩展名为 `.cigoues` 的三份 Kontakt 官方手册 PDF。
> 研究日期：2026-12-19。
> 最终结论：**在不知道攻击者 RSA-2048 私钥或原始每文件 key/IV 的前提下，这三份文件没有可行的解密办法。** 已确认的加密设计是每文件独立 AES-128-CBC + PKCS#7，末尾追加 RSA-2048 封装的 `key ‖ IV`；key/IV 由 `RtlRandomEx` 生成，不能只靠加密时间枚举。该结论来自同月样本的静态分析；受害者对应的确切 `.cigoues` 样本未取得，这一点在下文明确列为边界。

> 安全声明：本项目**没有运行、加载、调试或模拟执行任何恶意样本**。对样本只做了读取、哈希、纯字节变换、反汇编和反编译；仅在干净的 Python 进程里调用了本机微软 `ntdll.dll` / `bcrypt.dll` 的公开 API 作为对照。样本目录 `data/samples/` 中的原件未修改；不可直接双击或 `rundll32` 运行 `data/malware/` 里的任何 `.bin`。

---

## 目录

1. [执行摘要](#1-执行摘要)
2. [安全边界与证据说明](#2-安全边界与证据说明)
3. [目录结构](#3-目录结构)
4. [受害者样本与官方 PDF 核验](#4-受害者样本与官方-pdf-核验)
5. [密文结构测量](#5-密文结构测量)
6. [公开情报背景：Magniber v3](#6-公开情报背景magniber-v3)
7. [同月样本来源与第一阶段解码](#7-同月样本来源与第一阶段解码)
8. [Stage1 逆向：API 解析、密钥生成与加密](#8-stage1-逆向api-解析密钥生成与加密)
9. [为什么不能按时间枚举密钥](#9-为什么不能按时间枚举密钥)
10. [RSA 私钥与公开泄露密钥测试](#10-rsa-私钥与公开泄露密钥测试)
11. [已知原文能做什么、不能做什么](#11-已知原文能做什么不能做什么)
12. [工具与脚本说明](#12-工具与脚本说明)
13. [IDA/REA 逆向产物](#13-idarea-逆向产物)
14. [复现流程](#14-复现流程)
15. [哈希与静态 IOC 清单](#15-哈希与静态-ioc-清单)
16. [局限性与未决问题](#16-局限性与未决问题)
17. [最终结论与处置建议](#17-最终结论与处置建议)
18. [参考资料](#18-参考资料)

---

## 1. 执行摘要

### 1.1 能确认的事实

- 本案三份 `.cigoues` 文件（本地复核时置于 `data/samples/`），大小分别为 4,771,456、6,149,120、1,081,552 字节，本地修改时间集中在 2022-05-19 11:54:11 前后约 36 秒内。
- 三份文件的内容与 Best Service 重新提供的三份官方 PDF **长度高度一致**：密文 = 官方 PDF 经 16 字节块 PKCS#7 填充后的长度 + 末尾 256 字节。额外字节分别是 272 / 262 / 270，恰好等于 `16 + 256`、`6 + 256`、`14 + 256`。
- 密文中没有 `%PDF-`、`startxref`、`%%EOF`、`endstream` 等明文标记；与对应官方 PDF 不存在任意偏移的连续 16 字节相同片段。
- 密文正文和 256 字节尾部都接近均匀高熵，没有 ECB 块碰撞、弱流密码周期或跨文件明显复用。
- 通过对一枚同一时期（2022-05-11）的 Magniber MSI 载荷做纯静态分析，还原出以下**样本内实现**：
  - 外层 DLL 导出 `tptp4b6571`，以链式 XOR 解码出 45,620 字节的 x64 stage1 核心。
  - 核心使用 CryptoAPI（`Microsoft Enhanced RSA and AES Cryptographic Provider`）。
  - **每个文件独立生成 16 字节 AES-128 key 和 16 字节 IV**。
  - key/IV 字节来自 `sub_100015B0`：每字节取 `TickCount` 作为种子，连续调用 `RtlRandomEx`（不是 `RtlUniform`），累加 `% 255`，再 `% 250 + 3`。
  - 加密方式为 AES-128-CBC（`KP_MODE = 4`，值 `CRYPT_MODE_CBC = 1`），`KP_IV = 1`，1 MiB 分块 `CryptEncrypt`，PKCS#7 填充。
  - 内置一枚 RSA-2048 公钥（`e = 65537`），对 32 字节的 `key ‖ IV` 做 RSA 加密，得到 256 字节并追加到文件末尾。
- 同月样本的 RSA 模数与公开泄露的 177 把 NTT 相关私钥模数均不匹配；用这 177 把私钥对三份 `.cigoues` 的 256 字节尾部做了 1,061 次 RSA 尝试，结构命中为 0。
- 本机干净进程实测表明：`RtlRandomEx` 的**返回值不等于 `*Seed`**，相同种子在不同进程中返回值不同，同进程重复调用返回值也不同；而 `RtlUniform` 是确定性 LCG。结合反编译，`RtlRandomEx` 依赖进程内全局 128 项状态表、`RtlpRandomExAuxVarY`、进程 Cookie 以及硬件 `RDRAND`，因此**仅凭文件时间和 15.625 ms 的 tick 粒度无法重算 key/IV**。

### 1.2 不能确认或不能做到的事

| 事项 | 结论 | 说明 |
| --- | --- | --- |
| 解密三份 `.cigoues` | **不可行** | 缺少 RSA-2048 私钥或每文件原始 key/IV；没有发现算法弱点或可用公开解密器 |
| 从已知官方 PDF 反推密钥 | **不可行** | 已知原文只能作为候选密钥的验证 oracle；AES-128 密钥空间为 `2^128` |
| 用加密时间枚举 `TickCount` 种子 | **不可行** | 样本调用的是带进程全局状态和 `RDRAND` 的 `RtlRandomEx`，不是纯 LCG 的 `RtlUniform` |
| 用公开泄露的 177 把私钥解封 | **失败** | 0 个结构命中；样本内置模数不在该集合中 |
| 证明受害者的样本与分析的 2022-05-11 样本逐字节相同 | **不能** | 样本后缀是 `gdecwhw`、互斥体是 `b5x8202hy1`，而受害者文件后缀是 `.cigoues`；同月样本只证明共享核心设计 |
| 归类 `stage1_preblob.bin` | **未完成** | 3,621 字节高熵数据，不在密钥/加密路径上，不影响最终结论 |

---

## 2. 安全边界与证据说明

### 2.1 操作红线

整个研究过程中遵守以下约束：

- **绝不运行样本**：不双击、不 `rundll32`、不 `regsvr32`、不加载为 DLL、不通过 `ctypes` 加载、`.NET` 反射加载或模拟执行。
- `data/samples/` 中三份 `.cigoues` 文件只读；所有派生文件写入隔离的本地 `data/malware/` 或 `data/work/`，并保持 `.bin` 扩展名以避免误执行。
- 从 MalwareBazaar 下载的压缩包用 7-Zip 单独解压，不执行其中任何内容；`MB_API_KEY` 只从环境变量 `MB_API_KEY` 读取，不写入仓库文件。
- 没有把受害者的 `.cigoues` 文件上传到任何在线服务。
- 只有在**干净的本机 Python 进程**中调用微软 `ntdll.dll` 的 `RtlRandomEx` / `RtlUniform`、`KUSER_SHARED_DATA` 读取，以及 `bcrypt.dll` 的 AES 原语，用作对照和离线验证；这些调用不接触样本代码。

### 2.2 证据分级

为了避免把推断写成事实，本文沿用调研文档的分级：

| 标记 | 含义 |
| --- | --- |
| 【A】 | 代码级证据：反汇编/反编译/字节测量可直接看到 |
| 【B】 | 公开分析或公开仓库的陈述，有来源但本次未复现全部细节 |
| 【C】 | 基于 A/B 与实测事实的推断 |

---

## 3. 目录结构

公开仓库只包含文档、脚本、经筛选的文本/JSON 证据以及数据目录说明；受害者密文、官方 PDF、恶意软件载荷、推导出的 `.bin`、IDA 数据库和泄露的 RSA 私钥均不随仓库分发。下列 `data/` 子目录由使用者按需在本地创建。

```text
magniber-cigoues-research/
├─ README.md                              # 项目首页：结论、结构、快速开始与边界
├─ LICENSE                                # 脚本与文档的许可说明
├─ .gitignore                             # 排除样本、PDF、私钥、派生件与本地产物
├─ docs/
│  ├─ case-verification.md                # 面向受害者的案例核验、工具适用范围与恢复建议
│  ├─ static-analysis.md                  # 本文件：完整静态分析与复现记录
│  └─ public-research.md                  # Magniber v3 公开资料调研与证据分级
├─ scripts/                               # 只读分析、核验、探针与恢复验证脚本
│  ├─ verify_manuals.py
│  ├─ analyze_ciphertext.py
│  ├─ mb_query.py
│  ├─ decode_stage1.py
│  ├─ inspect_stage1_blobs.py
│  ├─ api_hash_map.py
│  ├─ hash_check.py
│  ├─ dotnet_static.py
│  ├─ try_leaked_keys.py
│  ├─ verify_key.py
│  ├─ probe_rtlrandom.py
│  ├─ probe_kuser.py
│  └─ probe_fresh_process.py
├─ evidence/
│  ├─ verification.json                   # 三份密文与官方 PDF 的核验结果
│  ├─ structure-analysis.json             # 密文统计结构测量
│  ├─ stage1_rsa_pubkey.json              # 样本内置 RSA-2048 公钥
│  ├─ ntt-keys-moduli.json                # 177 把公开泄露私钥的模数清单（不含私钥）
│  ├─ ida/                                # 筛选后的反汇编/反编译文本与 API 哈希映射
│  └─ probes/                             # 干净进程 API 探针输出（UTF-8）
└─ data/                                  # 数据目录说明；实际文件不入库
   ├─ README.md
   ├─ samples/                           # 本地：三份 .cigoues 密文（不提交）
   ├─ pdfs/                              # 本地：三份官方 PDF（不提交）
   ├─ malware/                           # 本地：同月载荷、解码产物与 IDA 数据库（不提交）
   ├─ ntt-keys/                          # 本地：公开泄露的 .der 私钥（不提交）
   └─ work/                              # 本地：临时 JSON、日志与测试输出（不提交）
```

> 证据文件 `evidence/ida/*` 是为透明复核而保留的小型反汇编/反编译摘录；完整 IDA 数据库和 `ntdll.dll` 本机副本不在仓库中。

---

## 4. 受害者样本与官方 PDF 核验

核验脚本：[`verify_manuals.py`](../scripts/verify_manuals.py)  
结果：[`evidence/verification.json`](../evidence/verification.json)

### 4.1 三份密文的基本事实

| 密文文件 | 密文大小（字节） | 本地 mtime | SHA-256 |
| --- | ---: | --- | --- |
| `Emotional Viola Manual.pdf.cigoues` | 4,771,456 | 2022-05-19 11:54:11.053831 +08:00 | `95a66f4885b48e00215924fbc81dd90b36205b9f16858e27a67b2fe9edf6e85a` |
| `Emotional Cello V.1.5 Manual.pdf.cigoues` | 6,149,120 | 2022-05-19 11:54:11.032424 +08:00 | `c0dc4f616793d2c74960e38b18fc83a2223b0fe6684f7d3c2faabbeaea1a4bd8` |
| `Emotiona_Violin_Manual.pdf.cigoues` | 1,081,552 | 2022-05-19 11:54:11.067958 +08:00 | `44803cfa28fe0d63638633f3bb93c053e424dc9624e7b2fa5d73656b6acd74f7` |

三份密文中 PDF 标记计数均为 0：

```text
%PDF- = 0, startxref = 0, %%EOF = 0, endstream = 0
```

### 4.2 与官方 PDF 的长度和填充对照

| 官方 PDF（本地 `data/pdfs/`） | 官方字节数 | SHA-256 | 密文额外字节 | 若为 PKCS#7 + 256 的期望值 | 对应 PKCS#7 填充长度 |
| --- | ---: | --- | ---: | ---: | ---: |
| `Emotional Viola Manual.pdf` | 4,771,184 | `07a766931b0b4922b9604b89dbe5c38b9c66ef45f80f49e495603336d9c7800d` | 272 | 272 | 16 |
| `Emotional Cello V.1.5 Manual.pdf` | 6,148,858 | `707d02089cff7dee369085a1392a4656fdde63a601c95d4332b978cff42f070a` | 262 | 262 | 6 |
| `Emotiona_Violin_Manual.pdf` | 1,081,282 | `9bd55dca4f14a0ac4aac95c49f9011103f445c1f01aadb425d389c90056fd1b0` | 270 | 270 | 14 |

- `PKCS#7` 填充长度满足 `k = 16 - (len(plain) mod 16)`，所以 `len(cipher) = len(plain) + k + 256`。
- Viola 的明文长度正好是 16 的倍数，因此需要完整补一个 16 字节填充块，额外字节为 `16 + 256 = 272`。
- `verify_manuals.py` 还检查了“密文与官方 PDF 在任意偏移上是否存在连续 16 字节相同片段”，结果三个均为 `shares_any_16_consecutive_bytes: false`。

### 4.3 官方 PDF 来源与重下载限制

三份 PDF 的来源链接：

- Emotional Viola：<https://www.bestservice.com/fr/emotional_viola.html>，PDF：<https://ms.bestservice.com/download_files.php/10117/en>
- Emotional Cello：<https://www.bestservice.com/fr/emotional_cello.html>，PDF：<https://ms.bestservice.com/download_files.php/10120/en>
- Emotional Violin：<https://www.bestservice.com/fr/emotional_violin.html>，PDF：<https://ms.bestservice.com/download_files.php/9550/en>

**限制**：重新下载的官方 PDF 与 2022-05-19 受害者电脑上被加密的“加密前原件”是否逐字节相同，无法证明（厂商可能更新过文件）。因此已知原文只用于验证候选密钥和比对结构，不能据此断言“重新下载的 PDF 就是每份密文对应的确切明文”。

---

## 5. 密文结构测量

脚本：[`analyze_ciphertext.py`](../scripts/analyze_ciphertext.py)  
结果：[`evidence/structure-analysis.json`](../evidence/structure-analysis.json)

### 5.1 单文件统计

| 文件 | 正文是否 16 字节对齐 | 正文字节熵（bit/B） | 尾部 256 字节熵（bit/B） | 尾部零字节数 | 填充期望 | 对齐块碰撞 | 弱流周期性 |
| --- | --- | ---: | ---: | ---: | ---: | ---: | --- |
| Emotional Viola | 是 | 7.9998 | 7.1878 | 1 | 16 | 0 | 无 |
| Emotional Cello | 是 | 7.9998 | 7.1941 | 0 | 6 | 0 | 无 |
| Emotional Violin | 是 | 7.9998 | 7.2165 | 2 | 14 | 0 | 无 |

说明：

- “对齐块碰撞”比较的是官方 PDF 与密文在 16 字节边界上的块，0 次碰撞符合 CBC/流式高熵加密的表现，不符合 ECB 的典型特征。
- “弱流周期性”是把密文与对应原文逐字节异或成候选“密钥流”后检查滞后重复，未发现重复周期。
- 1/256 ≈ 0.003906；观测到的滞后 16 相等比例 0.00388 / 0.00390 / 0.00395 与随机基线一致。

### 5.2 跨文件比较

- Viola 与 Cello 的官方 PDF **前 16 字节相同**（`255044462d312e360d25e2e3cfd30d0a`），但两份密文的**首块不同**（`e373cd5b...7c82` 对 `84b83ebb...af58`）。
- 三组两两比较的候选密钥流相等比例分别为 0.00387、0.00388、0.00396，都在 1/256 的随机水平附近。
- 三组两两比较的 256 字节尾部相等比例分别为 0.0、0.00391、0.00781；考虑样本仅 256 字节，属于随机波动。
- 没有发现跨文件复用密钥流、IV 或相同尾部的证据；这与静态分析中“每文件独立 key + IV、每次 RSA 加密产生不同 256 字节尾部”一致。

> 注意：这些统计只说明“存在这种迹象、与算法一致”，本身不能单独证明具体算法；算法结论来自第 8 节对同月样本的代码级逆向。

---

## 6. 公开情报背景：Magniber v3

完整调研见公开资料分册 [`public-research.md`](public-research.md)。本节只摘录与本案直接相关的部分。

### 6.1 世代约定

| 世代 | 时间与特征 | 与本案关系 |
| --- | --- | --- |
| v1 | 2017，`.kgpvwnr` 固定密钥版 | 不适用 |
| v2 | 2018–2019，混合加密版（GetTickCount 种子的 MPRNG + RSA-2048-OAEP） | 不适用；部分公开恢复方法针对的是旧版 |
| v3 | 2021-04 起的 native x64 shellcode 核心；投放方式历经 2021-11、2022-01 APPX、2022-02～05 MSI、2022-07 CPL、2022-09 JS/JSE、2023 MSI 等 | 本案 2022-05 属于该世代时间段 |

### 6.2 v3 的核心设计（公开资料与本次逆向一致）

- 加密核心是 native x64 代码，**不是 .NET 程序**；.NET 只在部分 JS/JSE 投放链中作为加载器出现。
- 文件使用 **AES-128-CBC + PKCS#7 填充**，按 1 MiB（`0x100000`）分块处理。
- **每个文件独立生成 key 和 IV**，不是全盘共用一把密钥。
- 公钥包装使用 RSA-2048，且每个构建的 RSA 密钥对不同。
- 2021 版与 2022 版在 CryptoAPI/其他实现的细节上有差异；本次同月样本直接确认使用的是 CryptoAPI `CryptEncrypt` 路径。

---

## 7. 同月样本来源与第一阶段解码

### 7.1 样本来源与身份

| 字段 | 值 |
| --- | --- |
| 来源 | MalwareBazaar，按标签 `Magniber` 查询 2022-04-01 至 2022-07-01 的样本，再选取 2022-05-11 的 MSI 载荷 |
| 载荷（解压后 DLL）SHA-256 | `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358` |
| 归档文件名 | `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358.zip`（MalwareBazaar 以载荷 SHA-256 命名归档） |
| 归档文件实际 SHA-256 | `03633702b76e24ff49b7956776c077a35cf013bfb3445faa85e44d8667139df8` |
| 解压后原文件名 | `Binaryltamwpuw3rs8k.dll` |
| 载荷大小 | 1,197,568 字节 |
| 载荷保存名 | `data/malware/magniber_payload_14dbcc8f.bin` |

样本内的关键静态特征：

- 硬编码加密后缀：`gdecwhw`（7 个字符）
- 互斥体：`\BaseNamedObjects\b5x8202hy1`
- 加密提供者：`Microsoft Enhanced RSA and AES Cryptographic Provider`
- 勒索信名称：`README.html`
- 其他 GadgetToJScript/URL 相关字符串

**它与受害者的关系**：受害者文件后缀是 `.cigoues`，而这枚样本硬编码的是 `gdecwhw`；两者**不是同一个构建**。它只能说明 2022 年 5 月 Magniber 的核心加密设计，不能证明受害机器上的样本与它逐字节相同。

### 7.2 外层 DLL 与链式 XOR 解码

外层 DLL 是 x64 PE，包含 `.text` 和 `.hdata` 两个节。静态分析得到：

1. 导出函数 `tptp4b6571` 进入 `0x180001507` 附近的跳转链。
2. 通过 `NtAllocateVirtualMemory` 申请 RWX 缓冲区。
3. 进入 `sub_1800012CC`，对源数据做链式 XOR：

```c
/* 源：ImageBase + 0x8821B（返回地址 + 0x86A8C） */
/* 长度：0xB234 = 45,620 字节；初值 prev = 0 */
for (i = 0; i < 0xB234; i++) {
    prev = src[i] ^ prev ^ 0xC2;
    out[i] = prev;
}
/* 之后 call 到 out */
```

对应工具：[`decode_stage1.py`](../scripts/decode_stage1.py)；相关 IDA 输出：`evidence/ida/entry_chain.txt`、`evidence/ida/sub_12cc_chain.txt`、`evidence/ida/low_region_disasm.txt`。

| 派生文件 | 大小 | SHA-256 | 说明 |
| --- | ---: | --- | --- |
| `data/malware/decoded_stage1.bin` | 45,620 | `29267b7223a4d5d43405563a2463dedbd300961d3eb851bd80d27dac5f1f09ed` | 解码得到的 x64 核心，IDA 映射基址取 `0x10000000` |
| `data/malware/stage1_preblob.bin` | 3,621 | `a6a56e8266792f7ef8911308d03ed960dcce1bb122c01851175429953b318769` | 位于源数据之前的非零区域，高熵未归类 |

---

## 8. Stage1 逆向：API 解析、密钥生成与加密

Stage1 在 IDA 中的基址是 `0x10000000`。本节偏移均相对该基址或对应字节位置。

### 8.1 尾部载荷区（`0x4A5D` 之后）

`decoded_stage1.bin` 的 `0x4A5D..0xB233` 并非第二份核心，而是可打印的 GadgetToJScript 风格载荷与字符串（熵约 5.37，92.8% 可打印）：

| 偏移 | 内容 |
| --- | --- |
| `0x512D`、`0x553F`、`0x63AA` | 三段 `.sct` XML 字符串 |
| `0x6E69` | `regsvr32.exe scrobj.dll /s /u /n /i:../../../Users/Public/r3466gu4g4` |
| `0x6EAE` | `cmd /c "start fodhelper.exe"` |
| `0x6ECB` | `cmd /c "start compmgmtlauncher.exe"` |
| `0x6F00` 起 | HTML + JScript 载荷数组 |
| 其他 | `C:\Users\Public\...`、`README.html`、`gdecwhw` 等 UTF-16LE/ASCII 字符串 |

这些内容属于初始访问、UAC 绕过或后续载荷，不参与文件密钥生成。

`stage1_preblob.bin`（3,621 字节，熵 7.9434）没有有意义的 ASCII/UTF-16 字符串，套用同一链式 XOR 也不会变成 PE 或可读代码；目前保持“未归类”，但不影响密钥路径结论。

### 8.2 API 解析器与哈希算法

Stage1 不解码导入表，而是通过导出表遍历 + ROR13 哈希解析 API。`hash_check.py` 和 `api_hash_map.py` 还原并验证了以下算法：

```python
MASK = 0xFFFFFFFF

def ror13(data: bytes, fold_ascii_upper: bool = False) -> int:
    h = 0
    for b in data:
        h = ((h >> 13) | (h << 19)) & MASK
        if fold_ascii_upper and b >= 0x61:
            b -= 0x20
        h = (h + b) & MASK
    return h

def api_hash(module: str, export_name: str) -> int:
    # 模块名：UTF-16LE 字节 + 两个 NUL 字节；每个字节 >= 0x61 时减 0x20（大小写折叠）
    module_part = ror13(module.encode("utf-16-le") + b"\x00\x00", fold_ascii_upper=True)
    # 导出名：ASCII + 结尾 NUL；NUL 本身也参与旋转和相加，不折叠大小写
    name_part = ror13(export_name.encode("ascii") + b"\x00")
    return (module_part + name_part) & MASK
```

关键细节：

- 模块名按 `UNICODE_STRING.MaximumLength` 的字节数循环，因此结尾的 `00 00` 被计入两次旋转/相加。
- 导出名循环到 NUL，但**NUL 字节自身也被旋转并累加**，循环多执行一次。
- 模块名对 `>= 0x61` 的字节减 `0x20`；导出名不折叠大小写。
- 最终哈希 = `(module_part + name_part) & 0xFFFFFFFF`。

在 35 个本机 System32 DLL 的 20,108 个导出名上验证，10 个解析点全部唯一命中：

| 调用点偏移 | 哈希 | 解析结果 |
| ---: | --- | --- |
| `+0x0186` | `0x07D6774C` | `kernel32.dll!LoadLibraryW` |
| `+0x15D3` | `0x70C084FF` | `ntdll.dll!RtlRandomEx` |
| `+0x1613` | `0x6BCED369` | `kernel32.dll!GetTickCount` |
| `+0x1A54` | `0x42131B45` | `advapi32.dll!CryptAcquireContextW` |
| `+0x1A68` | `0x24FFC058` | `advapi32.dll!CryptImportKey` |
| `+0x1A76` | `0xCFD1BDA1` | `advapi32.dll!CryptSetKeyParam` |
| `+0x1A83` | `0x0ED7C652` | `advapi32.dll!CryptEncrypt` |
| `+0x1A91` | `0x0E95AC43` | `advapi32.dll!CryptDestroyKey` |
| `+0x1AA2` | `0x2733D478` | `advapi32.dll!CryptReleaseContext` |
| `+0x37FA` | `0x876F8B31` | `kernel32.dll!WinExec` |

映射结果保存在 [`evidence/ida/stage1_api_map.txt`](../evidence/ida/stage1_api_map.txt)，原始调用点和哈希见 `evidence/ida/stage1_hashes.json`。

补充：

- `WinExec` 调用点（`+0x37FA`）附近可见构造 `cmd /c "start ..."` 命令的代码，涉及 `http://`、`microsoft-edge:http://`、`lawpost.info` 以及后缀相关字符串；这是 URL/执行辅助，不参与密钥生成。
- `LoadLibraryW` 用于按需加载加密相关 DLL（如 `advapi32.dll`）。
- **最关键的一点**：样本解析的是 `ntdll!RtlRandomEx`（`0x70C084FF`），不是 `RtlUniform`。

### 8.3 每文件 key/IV 的字节生成函数 `sub_100015B0`

反汇编见 `evidence/ida/stage1_rand_disasm.txt`，反编译见 [`evidence/ida/stage1_helpers.c`](../evidence/ida/stage1_helpers.c) 的 `sub_100015B0`，调用者见 `stage1_drive.c` 与 `stage1_rand_callers.txt`。

调用约定：

- `ecx`（`a3`）= 每字节累加次数 = `10`
- `edx`（`a4`）= 最终取模 = `250`
- 调用方在返回值上加 `3` 后写入 key/IV 字节

清理后的逻辑：

```c
/* sub_100015B0(a3=10, a4=250) 的等价描述 */
uint32_t gen_byte(uint32_t iters, uint32_t mod) {
    uint32_t sum = 0;

    for (uint32_t i = 0; i < iters; i++) {
        uint32_t seed = *(uint32_t *)(KUSER_SHARED_DATA + 0x320); /* TickCount 低 32 位 */
        if (seed == 0) {
            seed = GetTickCount();                                 /* 仅在 tick 为 0 时回退 */
        }

        uint32_t v1 = RtlRandomEx(&seed);   /* 调用后 seed 变成新 LCG 状态 */
        seed = v1;                          /* 关键：把第一次调用的“返回值”作为下一次的种子 */
        uint32_t v2 = RtlRandomEx(&seed);   /* 实际取用的是第二次调用的返回值 */

        sum += v2 % 255;
    }
    return sum % mod;                       /* mod = 250 */
}

/* 调用者：key[i] = (uint8_t)(gen_byte(10, 250) + 3); */
```

由此可得：

- 每个 key/IV 字节 = `(sum % 250) + 3`，范围为 `0x03..0xFC`。
- 每个字节执行 2 × 10 = 20 次 `RtlRandomEx` 调用。
- key 为 16 字节、IV 为 16 字节，各自调用 16 次 `gen_byte`；每个文件共 32 个字节、640 次 `RtlRandomEx` 调用。
- 如果 `TickCount` 为 0，才会回退到 `GetTickCount`（哈希 `0x6BCED369`）。
- 生成器不止在生成 key/IV 时调用：Stage1 在 `+0x0A58` 处已调用过 `sub_100015B0`（用于扩展名池随机化）；并且该 PRNG 状态与进程内堆随机数等其它调用者共享，因此正式生成 key/IV 时状态早已被推进。

调用处的反汇编骨架（`evidence/ida/stage1_rand_disasm.txt`）：

```asm
; main loop: 每次从 KUSER_SHARED_DATA+0x320 复制 24 字节，取低 32 位
01602: mov     eax, dword ptr [rsp+58h+var_38]   ; TickCount.LowPart
0160a: test    eax, eax
0160c: jnz     short loc_1000161E
0160e: mov     ecx, 6BCED369h                    ; kernel32!GetTickCount
01613: call    sub_10000008
01618: call    rax
0161a: mov     [rsp+58h+arg_0], eax
0161e: lea     rcx, [rsp+58h+arg_0]
01623: call    r14                               ; ntdll!RtlRandomEx(&seed)
01626: lea     rcx, [rsp+58h+arg_0]
0162b: mov     [rsp+58h+arg_0], eax              ; seed = 第一次返回值
0162f: call    r14                               ; ntdll!RtlRandomEx(&seed)
...
01635: mov     ecx, eax
0163c: mul     ...
01641: imul    edx, edx, 0FFh                    ; % 255
01647: sub     ecx, edx
0164c: add     ebx, ecx
...
01664: div     esi                               ; sum % 250
0166b: mov     al, dl
```

### 8.4 CryptoAPI 加密流程

相关反编译：`evidence/ida/stage1_drive.c`（约 `sub_100019B0`，行 880–1260）；反汇编：`evidence/ida/stage1_setkeyparam_disasm.txt`、`evidence/ida/stage1_loop_disasm.txt`。

1. 通过 `CryptAcquireContextW` 获取 `Microsoft Enhanced RSA and AES Cryptographic Provider` 上下文。
2. 生成 16 字节 key 和 16 字节 IV（见 8.3）。
3. 构造 `PLAINTEXTKEYBLOB`：

| 字段 | 值 | 含义 |
| --- | --- | --- |
| 首 DWORD | `0x00000208` | 小端字节 `08 02 00 00`：`bType=0x08`（PLAINTEXTKEYBLOB）、`bVersion=0x02` |
| 算法 ID | `0x660E` | `CALG_AES_128` |
| `cbKey` | `16` | 密钥字节数 |
| 后续 16 字节 | key | 实际密钥 |

4. `CryptImportKey(hProv, blob, 28, 0, 0, &hKey)`。
5. 设置模式：

```c
CryptSetKeyParam(hKey, KP_MODE /* 4 */, &mode_cbc /* CRYPT_MODE_CBC == 1 */, 0);
CryptSetKeyParam(hKey, KP_IV   /* 1 */, iv, 0);
```

6. 以 1 MiB（`0x100000`）分块调用 `CryptEncrypt`，对文件内容加密并写回；采用 PKCS#7 填充。
7. 最后调用 `CryptDestroyKey` 和 `CryptReleaseContext`。

> **常量核对**：上述 `KP_MODE = 4`、`KP_IV = 1`、`CRYPT_MODE_CBC = 1`、`CRYPT_MODE_ECB = 2` 取自 Windows SDK 头文件 `um/wincrypt.h`（不同 SDK 版本中的常量值一致）。`KP_MODE` 的参数值是 4，而传给它的 CBC 模式值是 1；`KP_IV` 的参数值本身也是 1，不要将两者混淆。样本第一次 `CryptSetKeyParam` 传的是“模式参数 + 值 1（CBC）”，第二次才是“IV 参数 + IV 缓冲区”。

### 8.5 RSA-2048 公钥与 256 字节尾部

在 Stage1 数据区 `0x3BCB` 处提取到 RSA `PUBLICKEYBLOB`，结果保存在 [`evidence/stage1_rsa_pubkey.json`](../evidence/stage1_rsa_pubkey.json)：

- 位数：2048 bit
- 指数：`65537`（`0x10001`）
- 模数：

```text
c6cf1b2385e1411f4e79f193bede3d19373a5a6052a7765196e471705dff0a08
ced6cecb8ba7685349df0ec924adf71916ba0d245e181c0f02069166fceaebf0
82413655e182e722939447c603378fd635988bcfd3fbf75f4362000f9f16d239
5c31b06366e4143797ff4439fefa9b47702ab9777f4229209d4b4db020344e2e
c85e9f2fead99534dee5e9a78e5fe57a0223ed05d0064ee10eb9f49ed88b0cc8
d64456cd4ba043aea13cdd26c2cdb85dd80ea006fa8479ba7994d428cf8c9898
7f38e8db061896bf32851fb18fcab4ab3eb09289ba997f44d1be7b4e69aed73d
285d17a9369958f4d730abf9688ffb96556db82af525d6f072eba55e36902aef
```

样本流程：

1. 将 16 字节 key 和 16 字节 IV 拼成 32 字节缓冲区 `key ‖ IV`。
2. 使用内置 RSA-2048 公钥对该 32 字节做 RSA 加密，输出 256 字节。
3. 把 256 字节追加在 AES-CBC 密文末尾。

因此，每份 `.cigoues` 文件的 `文件 = AES-128-CBC(PKCS#7(原文)) ‖ RSA-2048(key ‖ IV)`。在没有 RSA 私钥的情况下，尾部的 256 字节只能当作 RSA 密文，不能直接读出 `key ‖ IV`。

---

## 9. 为什么不能按时间枚举密钥

这是判断“能否绕过 RSA 私钥”的核心章节。

### 9.1 朴素思路与前提

单看 `sub_100015B0` 的输入，种子来自 `KUSER_SHARED_DATA + 0x320` 的 `TickCount.LowPart`。如果 `RtlRandomEx` 是像 `RtlUniform` 一样的纯函数：

```text
seed' = (2147483629 * seed + 2147483587) mod 0x7FFFFFFF
return seed'
```

那么在文件修改时间附近枚举有限个 tick 值，就可以重算每个候选 key/IV，再用三份官方 PDF 作为验证 oracle 判断是否正确。**但样本解析并调用的是 `RtlRandomEx`，而它在本机 Windows 上是带进程全局可变态并混合硬件随机数的导出函数。**

### 9.2 本机对照环境

本机为 Windows 10（`NtBuildNumber = 0x4A65`，build 19045），x64。只读探针结果（`evidence/probes/kuser-shared-data.txt`，UTF-8）：

| 项目 | 观测值 |
| --- | --- |
| `KUSER_SHARED_DATA + 0x260` NtBuildNumber | `0x4A65` |
| `KUSER_SHARED_DATA + 0x26C` NtMajorVersion / Minor | 10 / 0 |
| `KUSER_SHARED_DATA + 0x290` | `1`（RDRAND 支持标志被设置） |
| `KUSER_SHARED_DATA + 0x320` | `TickCount`，每隔 15.625 ms 加 1；实测约 64.8 次/秒 |
| `InterruptTime` / `SystemTime` | 100 ns 单位，0.2 s 约增加 2,000,000，排除它们是样本所用字段 |

### 9.3 `ntdll!RtlRandomEx` 的真实逻辑

对本机干净 `ntdll.dll` 的只读本地副本（该 DLL 及其 IDA 数据库不随仓库分发）做 IDA 反编译，结果见 [`evidence/ida/ntdll_rtlrandom.c`](../evidence/ida/ntdll_rtlrandom.c)：

```c
/* ntdll!RtlRandomEx @ 0x180043ca0（清理后的等价伪代码） */
__int64 RtlRandomEx(__int32 *Seed)
{
    RtlRunOnceExecuteOnce(&RtlpRandomExInit, RtlpInitRandomExVector, 0, 0);

    v2 = RtlpRandomExAuxVarY & 0x7F;                       /* 选择 128 项表中的一项 */
    v3 = (2147483629 * *Seed + 2147483587) % 0x7FFFFFFF;    /* LCG */
    *Seed = v3;                                            /* 只更新调用者的种子 */

    v4 = _InterlockedExchange(&RtlpRandomExConstantVector[v2], v3); /* 替换该表项，返回旧值 */

    if (KUSER_SHARED_DATA[0x290] != 0) {                   /* 本机为 1 */
        /* 尝试 rdrand edx，最多 10 次；成功则采用，失败则为 0 */
    } else {
        edx = 0;
    }

    v8 = edx ^ v4;                                         /* 返回值 = 旧表项 XOR RDRAND */
    _InterlockedExchangeAdd(&RtlpRandomExAuxVarY, v8);     /* 全局状态再推进 */
    return v8;
}
```

对应的反汇编关键片段：

```asm
180043cc2: mov     eax, [rbx]                         ; *Seed
180043ccb: mov     r8d, cs:RtlpRandomExAuxVarY
180043cd2: imul    r9, rax, 7FFFFFEDh
...
180043d0b: mov     [rbx], r9d                         ; 写回 *Seed
180043d0e: xchg    r9d, [rcx+r8*4]                    ; 交换 128 项表中的一项
180043d12: cmp     byte ptr ds:7FFE0290h, 0
180043d1a: jz      short loc_180043D3E
180043d22: rdrand  edx
...
180043d43: lock xadd cs:RtlpRandomExAuxVarY, ecx       ; 推进全局变量
180043d4e: mov     eax, r9d                           ; 返回旧表项 XOR RDRAND
```

而 `RtlUniform` 则是纯 LCG，返回值和写回的种子相同：

```c
ULONG __stdcall RtlUniform(PULONG Seed)
{
    unsigned __int64 v1 = (2147483629 * *Seed + 2147483587) % 0x7FFFFFFF;
    *Seed = (ULONG)v1;
    return (ULONG)v1;
}
```

### 9.4 `RtlpRandomExConstantVector` 的初始化

`RtlpInitRandomExVector` 的反编译见 [`evidence/ida/ntdll_random_init.c`](../evidence/ida/ntdll_random_init.c)：

```c
__int64 RtlpInitRandomExVector()
{
    int ProcessInformation;  /* NtQueryInformationProcess(ProcessCookie = 36) */
    NTSTATUS status = NtQueryInformationProcess(
        (HANDLE)-1, (PROCESSINFOCLASS)36, &ProcessInformation, 4, 0);
    if (status < 0) RtlRaiseStatus(status);

    uint32_t v2 = dword_180181388 ^ ProcessInformation;  /* ntdll 的 /GS 安全 Cookie */
    for (int i = 128; i != 0; --i) {
        v2 = (2147483629 * v2 + 2147483587) % 0x7FFFFFFF;
        *v1++ = v2;                                      /* 填充 128 项 RtlpRandomExConstantVector */
    }
    RtlpRandomExAuxVarY = (2147483629 * v2 + 2147483587) % 0x7FFFFFFF;
    return 1;
}
```

`dword_180181388` 是 ntdll 的 `/GS` 安全 Cookie 存储位置，由 `InitSecurityCookie` 在模块初始化时写入；初始向量因此依赖于**进程 Cookie 与 ntdll 安全 Cookie**，而不是只依赖系统时间。该向量和 `RtlpRandomExAuxVarY` 还被堆随机数 `RtlpHeapGenerateRandomValue32` 等其它调用者共享。

### 9.5 干净进程实测结果

以下探针只在干净 Python 进程中调用微软 `ntdll` 导出函数，不接触样本。

**(a) 不同新进程、相同种子**（`evidence/probes/fresh-process.txt`，脚本 `probe_fresh_process.py`）：

```text
pid=29852  seed_in=0x12345678  ret=0x3a1093a6  seed_after=0x3851eb51
pid=5568   seed_in=0x12345678  ret=0xc9e9ff13  seed_after=0x3851eb51
pid=31464  seed_in=0x12345678  ret=0xc310337f  seed_after=0x3851eb51
```

- 三个进程调用后的 `*Seed` 都是 `0x3851eb51`（因为 LCG 只由输入种子决定）。
- 但**返回值完全不同**：`0x3a1093a6` / `0xc9e9ff13` / `0xc310337f`。这直接证明了 `RtlRandomEx` 的返回值不是种子的纯函数。

**(b) 同一进程内重复调用**（`evidence/probes/rtlrandom.txt`，脚本 `probe_rtlrandom.py`）：

- 对两个固定种子每次重新传入同一个种子，连续 10 次返回值全部不同；例如对 `0x12345678` 的第一次返回 `0x49171710`，对 `0x0055592F` 的第一次返回 `0xd389c54e`。
- 按样本的回调链 `seed = RtlRandomEx(&seed); x = RtlRandomEx(&seed);` 从 `0x0055592F` 开始：`v1=0x36b30ebf`、`v2=0xef03c3ec`、`v2 % 255 = 163`；随后按样本“每轮重取 tick、两次调用”的 10 次迭代得到的 `b_k` 有 10 个不同值，`sum % 250 + 3 = 130`（该次运行）。
- 作为对照，`RtlUniform` 对固定种子每次都返回同一个值（返回 `*Seed`），10 次调用完全相同。

### 9.6 对样本密钥推导的直接含义

样本的每字节循环实际是：

```text
t = TickCount.LowPart（当前时刻的 tick；可能为 0 则 GetTickCount）
seed = t
v1 = RtlRandomEx(&seed)     # v1 依赖 RDRAND 与第 1 次选中的旧表项，不是纯 LCG
seed = v1
v2 = RtlRandomEx(&seed)     # 以 v1 为种子；此时 RDRAND、表状态和状态推进共同影响 v2
byte += v2 % 255
```

即使忽略 RDRAND，`RtlRandomEx` 的 128 项表、`AuxVarY`、初始 Cookie 以及之前对 `sub_100015B0` 的调用都会影响输出；在本机 `RDRAND` 支持标志为 1 的情况下，每次调用的返回值还直接异或硬件随机数。因此：

- 仅知道文件修改时间、只知道约 64.8 次/秒的 tick 粒度，无法重放或枚举 key/IV。
- 无法通过“固定一个 tick，算出一个候选 key/IV，再用 PDF 核对”的方式绕过 RSA 私钥。
- 即使在没有 `RDRAND` 的旧 CPU 上，全局表和初始 Cookie 仍是每个进程独立、攻击者无法从文件时间得知的状态；结论不依赖 RDRAND 单独存在。
- `RtlUniform` 的纯 LCG 枚举攻击不适用于本样本，因为样本用的是 `RtlRandomEx`。

**版本边界**：这里的本机反编译来自 Windows 10 19045 的 `ntdll.dll`；受害机器当年的具体 Windows 版本未知。样本调用 `RtlRandomEx` 是代码级事实；`RtlRandomEx` 的进程全局状态/非纯函数行为也在干净本机实测中得到直接验证。对不同 Windows 版本的具体常量可能存在差异，但“仅凭 tick 枚举”在本次可用证据下不成立。

---

## 10. RSA 私钥与公开泄露密钥测试

脚本：[`try_leaked_keys.py`](../scripts/try_leaked_keys.py)  
私钥目录：`data/ntt-keys/`（177 个 `.der`）  
模数清单：`evidence/ntt-keys-moduli.json`

### 10.1 测试方法

1. 从 NTT SH-SOC 公开仓库 `NTTSH-SOC/Threat_Research` 的 `Magniber/keys` 下载 177 个 `.der` 私钥（对应公开归类为 2023 年的一批 Magniber locker 密钥；不是 2022-05 的密钥）。
2. 解析 PKCS#1 / PKCS#8 DER，得到 `(n, e, d)`；所有密钥均为 2048 bit、`e = 65537`，177 个模数互不相同。
3. 对三份 `.cigoues` 密文的 256 字节尾部尝试 RSA 解密：
   - 对尾部字节序取大端/小端两种解释；
   - 对结果再按大端/小端检查是否为 PKCS#1 v1.5 type 2 结构：`00 02 ‖ 非零填充（≥8 字节） ‖ 00 ‖ M`，其中 `M` 长度应为 32 字节（AES-128 的 `key ‖ IV`）或 48 字节（AES-256 情形）。
4. 同时检查仓库中的 `HASHAREZADE_N` 是否出现在这 177 个泄露模数中。

### 10.2 实测输出

```json
{"keys_parsed": 177, "bits": [2048], "e_values": [65537],
 "distinct_moduli": 177, "contains_hasherezade_modulus": false}
{"rsa_operations": 1061, "structural_hits": []}
```

结论：

- 1,061 次 RSA 运算（`3 × 177 × 2` 中个别 `c >= n` 被跳过）没有任何符合 PKCS#1 v1.5 type 2 的结果。
- 这 177 把泄露私钥不是这三份文件对应的私钥；样本内置的 RSA 模数（`c6cf1b23…92aef`）也不在这 177 个模数中。
- 没有找到与 2022-05 这三份文件对应的公开泄露 RSA 私钥。

---

## 11. 已知原文能做什么、不能做什么

验证器：[`verify_key.py`](../scripts/verify_key.py)

### 11.1 工作原理

`verify_key.py` 使用 Windows CNG（`bcrypt.dll`）实现 AES ECB 单块原语，并在 Python 中组合 CBC：

- 不依赖第三方 Python 包。
- 支持 AES-128/192/256 的候选密钥验证。
- 对候选密钥解密最后一块，检查 PKCS#7 填充字节（`1..16` 且尾部连续 `k` 个字节均为 `k`）。
- 当提供已知明文时，再验证若干中间块（第 1 块、倒数第 2 块）和末块明文/长度；全部通过才标记 `key_confirmed`。
- 确认 key 后，可用首块关系 `P0 = D_K(C0) xor IV` 反推出首块 IV：`IV = D_K(C0) xor P0`。

### 11.2 值与边界

| 输入 | 能做什么 | 不能做什么 |
| --- | --- | --- |
| 官方 PDF（已知原文） | 验证候选 key、反推 IV（若 key 已候选命中） | 不能从原文和密文计算 key；不能缩小 AES-128 的 `2^128` 搜索空间 |
| 随机候选 key | 尾块 PKCS#7 通过率约 1/256（约 0.4%） | 假阳性需用已知原文块或更多密文过滤 |
| 三份文件中任意两份 | 可独立验证各自的 key/IV | 不能互相解密：每文件独立 key + IV，没有密钥/IV 复用证据 |
| RSA 尾部 256 字节 | 可检查某候选私钥是否解出合法 `key ‖ IV` | 不知道私钥时无法恢复 `key ‖ IV` |

`verify_key.py selftest` 已通过：对 AES-128/256 随机密钥，正确密钥被确认、错误密钥被拒绝、IV 可还原、CBC 加解密往返一致。

### 11.3 常见误区

- **“有官方 PDF 就能做 known-plaintext attack 解 AES”**：不能。现代 AES 没有可用的 known-plaintext 密钥恢复；已知原文只是验证器。
- **“同月样本已知，所以可以直接套用它的 key”**：不能。key 是每文件随机生成的，且样本的 RSA 密钥在每次构建中也不同。
- **“文件时间接近，所以 tick 相同，key 相同”**：不能。时间只影响种子输入，而 `RtlRandomEx` 过程有进程全局状态和硬件随机数；即使种子相同，返回值也实测不同。

---

## 12. 工具与脚本说明

所有脚本位于 `scripts/`，均可使用 `python -B -X utf8` 运行（`-B` 不生成 `.pyc`，`-X utf8` 使用 UTF-8 文本模式）。除 `verify_key.py` 调用系统 `bcrypt.dll`、PRNG/KUSER 探针调用 `ntdll.dll` / 读取 `KUSER_SHARED_DATA` 外，其余仅依赖 Python 标准库。除 `verify_key.py` 与三个探针脚本仅支持 Windows 外，其余脚本可在常见桌面平台上运行。

### 12.1 脚本总表

| 脚本 | 作用 | 输入/输出 | 是否接触样本执行 |
| --- | --- | --- | --- |
| `verify_manuals.py` | 只读核对三份 `.cigoues` 与官方 PDF：大小、标记、额外字节、任意偏移 16 字节共享 | 默认输入 `data/samples/`、`data/pdfs/`；stdout JSON，`--json` 另存 | 否，纯字节读取 |
| `analyze_ciphertext.py` | 只读密码结构统计：填充、熵、ECB 碰撞、弱流周期、跨文件复用 | 默认输入同上；`--json` 另存结果 | 否 |
| `mb_query.py` | 查询/下载 MalwareBazaar 样本元数据 | 需要环境变量 `MB_API_KEY`；子命令 `tag/sig/info/get` | 否（只下载，不运行） |
| `decode_stage1.py` | 复现外层 DLL → Stage1 的链式 XOR 解码，并生成 preblob | 默认输入 `data/malware/magniber_payload_14dbcc8f.bin`；默认输出 `decoded_stage1.bin` 与 `stage1_preblob.bin` | 否，纯字节 XOR |
| `api_hash_map.py` | 在本机 System32 DLL 导出表中解析 10 个 ROR13 API 哈希 | 默认输入 `evidence/ida/stage1_hashes.json`；默认 `%SystemRoot%\System32`；stdout 输出，`--out` 另存 | 否，只读导出表 |
| `hash_check.py` | 早期哈希枚举脚本：尝试模块编码、大小写折叠、结尾 NUL 等组合并打印命中；最终 10 个解析结果以 `api_hash_map.py` 为准 | 无命令行参数；输出命中列表 | 否 |
| `inspect_stage1_blobs.py` | 统计 Stage1 尾部与 preblob：字符串、UTF-16LE、窗口熵、链式 XOR 尝试 | 默认输入 `data/malware/` 下的派生文件；打印控制台结果 | 否 |
| `try_leaked_keys.py` | 用公开泄露 RSA 私钥尝试解封三份 256 字节尾部 | 默认输入 `data/samples/`、`data/ntt-keys/`；`--fetch` 下载；`--save-moduli` 保存模数清单 | 否，仅 RSA 运算和结构检查 |
| `probe_rtlrandom.py` | 在干净进程调用本机 `ntdll!RtlRandomEx`/`RtlRandom`/`RtlUniform`，对比纯函数性 | 无输入；打印控制台结果；仅 Windows | 只调用微软 ntdll，不调用样本 |
| `probe_kuser.py` | 读取 `KUSER_SHARED_DATA` 的版本、TickCount 偏移和变化速度 | 无输入；打印控制台结果；仅 Windows | 只读共享用户数据页 |
| `probe_fresh_process.py` | 启动 3 个干净子进程，用同一种子调 `RtlRandomEx` 对比返回值 | 无输入；打印每个子进程结果；仅 Windows | 只调用微软 ntdll |
| `verify_key.py` | AES 候选密钥验证、PKCS#7 检查、CBC 解密到新文件 | 子命令 `selftest`、`check`、`decrypt`；CNG `bcrypt.dll`；仅 Windows | 否，仅对本机输入字节做 AES |
| `dotnet_static.py` | 纯字节解析 `.NET` PE/COR20/元数据流/#Strings/#US 堆的辅助工具 | 输入 PE 路径；可选 `--all-strings`、`--max-us` | 否，绝不加载程序集 |

### 12.2 常用命令

以下命令均从仓库根目录运行。先按 [`data/README.md`](../data/README.md) 把本地输入放到对应目录。

核验密文与官方 PDF：

```powershell
python -B -X utf8 .\scripts\verify_manuals.py
python -B -X utf8 .\scripts\analyze_ciphertext.py --json .\data\work\structure-analysis.json
```

MalwareBazaar 查询/下载（密钥只注入环境变量，不写入文件）：

```powershell
$env:MB_API_KEY = "<从安全途径注入，不保存在仓库内>"
python -B -X utf8 .\scripts\mb_query.py info 14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358
python -B -X utf8 .\scripts\mb_query.py get 14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358 .\data\malware
# 归档用 7-Zip 单独解压；将载荷命名为 data\malware\magniber_payload_14dbcc8f.bin；不要运行或加载
```

解码、结构检查和 API 映射：

```powershell
python -B -X utf8 .\scripts\decode_stage1.py
python -B -X utf8 .\scripts\inspect_stage1_blobs.py
python -B -X utf8 .\scripts\api_hash_map.py --out .\data\work\stage1_api_map.txt
python -B -X utf8 .\scripts\hash_check.py
```

`api_hash_map.py` 默认读取当前 Windows 的 `%SystemRoot%\System32` 导出表，也可用 `--system32` 指定目录；不再依赖任何本机绝对路径。

公开泄露私钥测试：

```powershell
# data/ntt-keys 为空时会自动从 NTT 公开仓库下载；也可加 --fetch 强制检查更新
python -B -X utf8 .\scripts\try_leaked_keys.py --save-moduli .\data\work\ntt-keys-moduli.json
```

PRNG 与 KUSER 探针（仅 Windows）：

```powershell
python -B -X utf8 .\scripts\probe_rtlrandom.py
python -B -X utf8 .\scripts\probe_kuser.py
python -B -X utf8 .\scripts\probe_fresh_process.py
```

> 仓库中的 `evidence/probes/*.txt` 已统一转为 UTF-8。若要保存新的探针输出，请确保重定向结果不是 UTF-16LE（例如通过支持 UTF-8 的终端或 `Out-File -Encoding utf8` 保存）。探针只调用干净进程中的微软 API，不接触样本。

候选密钥验证与自检（仅 Windows）：

```powershell
# 使用内置合成明文自检；也可选 --plain 指定任意至少 128 字节的文件
python -B -X utf8 .\scripts\verify_key.py selftest

# 给出某个候选 128 位 key（hex）时，用官方 PDF 验证
python -B -X utf8 .\scripts\verify_key.py check ".\data\samples\Emotional Viola Manual.pdf.cigoues" `
    --plain ".\data\pdfs\Emotional Viola Manual.pdf" --key <32位hex密钥>

# 仅在 key/IV 已确认时使用；--out 必须是不存在的新路径
python -B -X utf8 .\scripts\verify_key.py decrypt ".\data\samples\Emotional Viola Manual.pdf.cigoues" `
    --key <32位hex密钥> --iv <32位hex IV> --out .\data\work\recovered_viola.pdf
```

`.NET` 静态解析辅助（只读字节，不加载程序集）：

```powershell
python -B -X utf8 .\scripts\dotnet_static.py .\data\malware\magniber_payload_14dbcc8f.bin
```

---

## 13. IDA/REA 逆向产物

### 13.1 本地数据库与本仓库保留的文本

逆向时在本地为以下对象建立了 IDA 数据库；它们体积大、含原始二进制/数据库内容，**不随本仓库分发**：

- 外层载荷的 IDA 数据库（`*.id0/.id1/.id2/.nam/.til`）。
- 解码后 Stage1 的 IDA 数据库（同样以 `0x10000000` 为基址）。
- 本机干净 `ntdll.dll` 副本及其同名 IDA 数据库，仅用于对照 PRNG 实现；该副本不是样本，也不入库。

公开仓库只保留筛选后的反汇编/反编译文本、哈希映射与 JSON 证据，位于 `evidence/ida/` 和 `evidence/`。这些文本可能包含反汇编得到的片段；它们仅用于安全研究与可复核性，不构成对第三方代码的再授权。

### 13.2 `evidence/ida/` 文件说明

| 文件 | 内容 |
| --- | --- |
| `entry_chain.txt` | 外层 DLL 导出 `tptp4b6571` 到入口跳转链的反汇编 |
| `low_region_disasm.txt` | 外层 DLL 低地址区域反汇编（含入口、分配与解码前路径） |
| `sub_12cc_chain.txt` | 外层 `sub_1800012CC` 链式 XOR 解码反汇编 |
| `stage1_core_disasm.txt` | Stage1 主核心区反汇编（约 4,001 行） |
| `stage1_resolver_disasm.txt` | Stage1 API 哈希解析器反汇编 |
| `stage1_hashes.json` | 从 IDA 收集的 `[调用点偏移, 哈希]` 列表（10 项） |
| `stage1_api_map.txt` | 10 个哈希解析结果 |
| `stage1_data_strings.txt` | Stage1 数据区字符串偏移 |
| `stage1_helpers.c` | 辅助函数反编译，含 `sub_100015B0` 密钥字节生成器 |
| `stage1_drive.c` | 加密主流程反编译（`sub_10002868`、`sub_100019B0`、`sub_10001678` 等） |
| `stage1_reflectiveloader.c` | 加载器/反射加载相关函数反编译 |
| `stage1_rand_disasm.txt` | `sub_100015B0` 的详细反汇编（KUSER 读取、两次 `RtlRandomEx`、`%255`/`%250`） |
| `stage1_rand_callers.txt` | `sub_100015B0` 的调用点；含 `+0x0A58` 的较早调用 |
| `stage1_setkeyparam_disasm.txt` | key blob 构造与 `CryptSetKeyParam`/`CryptImportKey` 调用附近的反汇编 |
| `stage1_loop_disasm.txt` | 1 MiB 分块加密循环的反汇编 |
| `stage1_readpath_disasm.txt` | 路径/枚举相关代码段反汇编 |
| `stage1_37f0_disasm.txt` | `WinExec` 附近的 URL/命令字符串构造反汇编 |
| `ntdll_rtlrandom.c` | 本机 `ntdll!RtlRandomEx` 与 `RtlUniform` 的反编译和反汇编 |
| `ntdll_random_init.c` | `RtlpInitRandomExVector` 的反编译、反汇编与交叉引用 |
| `ntdll_random_seed_const.txt` | 安全 Cookie 符号 `dword_180181388` 与向量/AuxVarY 的交叉引用 |

### 13.3 关键逆向路径小结

```text
tptp4b6571
  └─ 0x180001507 → 0x1800012CC
       └─ NtAllocateVirtualMemory + 链式 XOR(ImageBase+0x8821B, 0xB234, 0xC2)
            └─ decoded_stage1.bin (x64, 基址 0x10000000)
                 ├─ API 解析器：ROR13(module + export, 含 NUL) → 10 个 API
                 ├─ sub_100015B0：KUSER TickCount → RtlRandomEx ×2 → ... → key/IV 字节
                 ├─ CryptoAPI：CryptImportKey(AES-128) → KP_MODE=CBC → KP_IV → CryptEncrypt(1 MiB)
                 └─ RSA-2048 公钥：CryptEncrypt(key ‖ IV) → 256 字节 trailer
```

---

## 14. 复现流程

以下流程均为静态/只读步骤，**任何一步都不运行样本**：

1. **固定原件**：记录三份 `.cigoues` 的哈希、大小、mtime；只读复制/备份，不在原目录写文件。
2. **核对官方 PDF**：`verify_manuals.py` 与 `analyze_ciphertext.py` 复核长度、PKCS#7 填充、熵和哈希。
3. **取得同月样本（可选）**：通过 MalwareBazaar 查询标签 `Magniber` 的 2022-04 至 2022-07 样本，选定 SHA-256 `14dbcc8f...` 的归档；用 7-Zip 解压，载荷改名 `.bin`；记录哈希。
4. **外层静态分析**：在 IDA 中打开载荷 `.bin`；查看导出 `tptp4b6571`、`entry_chain.txt`、`sub_12cc_chain.txt`；用 `decode_stage1.py` 做纯字节 XOR 得到 `decoded_stage1.bin`。
5. **Stage1 静态分析**：将 45,620 字节原始 x64  blob 载入 IDA，加载基址设为 `0x10000000`；收集解析器调用点和哈希，运行 `api_hash_map.py`。
6. **跟踪加密路径**：阅读 `stage1_helpers.c` 的 `sub_100015B0`、`stage1_drive.c` 的 `sub_100019B0`、`stage1_setkeyparam_disasm.txt` 和 `stage1_loop_disasm.txt`；提取 `0x3BCB` 的 RSA 公钥到 `evidence/stage1_rsa_pubkey.json`。
7. **PRNG 对照**：把本机干净的 `%SystemRoot%\System32\ntdll.dll` 只读复制到隔离的本地工作目录（不要提交该副本或 IDA 数据库），在 IDA 中反编译 `RtlRandomEx`/`RtlUniform`/`RtlpInitRandomExVector`；运行三个探针脚本观察实际返回值。
8. **泄露私钥测试**：`try_leaked_keys.py` 下载/解析 177 把 `.der`，逐一对三份 trailer 做 RSA 和 PKCS#1 v1.5 结构检查。
9. **验证工具自检**：用 `verify_key.py selftest` 确认 CNG AES 验证器行为正确；不在没有密钥时伪造解密输出。

---

## 15. 哈希与静态 IOC 清单

### 15.1 受害者文件

```text
95a66f4885b48e00215924fbc81dd90b36205b9f16858e27a67b2fe9edf6e85a  Emotional Viola Manual.pdf.cigoues
c0dc4f616793d2c74960e38b18fc83a2223b0fe6684f7d3c2faabbeaea1a4bd8  Emotional Cello V.1.5 Manual.pdf.cigoues
44803cfa28fe0d63638633f3bb93c053e424dc9624e7b2fa5d73656b6acd74f7  Emotiona_Violin_Manual.pdf.cigoues
```

### 15.2 官方 PDF（重新下载版本）

```text
07a766931b0b4922b9604b89dbe5c38b9c66ef45f80f49e495603336d9c7800d  Emotional Viola Manual.pdf
707d02089cff7dee369085a1392a4656fdde63a601c95d4332b978cff42f070a  Emotional Cello V.1.5 Manual.pdf
9bd55dca4f14a0ac4aac95c49f9011103f445c1f01aadb425d389c90056fd1b0  Emotiona_Violin_Manual.pdf
```

### 15.3 同月样本与静态派生件

```text
03633702b76e24ff49b7956776c077a35cf013bfb3445faa85e44d8667139df8  14dbcc8f...zip（MalwareBazaar 归档）
14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358  magniber_payload_14dbcc8f.bin / 原 Binaryltamwpuw3rs8k.dll
29267b7223a4d5d43405563a2463dedbd300961d3eb851bd80d27dac5f1f09ed  decoded_stage1.bin
a6a56e8266792f7ef8911308d03ed960dcce1bb122c01851175429953b318769  stage1_preblob.bin
```

### 15.4 样本静态 IOC（仅作检测/识别参考）

- 加密后缀：`gdecwhw`（同月样本；受害者实际后缀为 `.cigoues`）
- 互斥体：`\BaseNamedObjects\b5x8202hy1`
- 加密提供者字符串：`Microsoft Enhanced RSA and AES Cryptographic Provider`
- 勒索信名：`README.html`
- 相关字符串/URL 片段：`lawpost.info`
- 样本内置 RSA-2048 模数：见 8.5 节

> 这些 IOC 来自 2022-05-11 的 `gdecwhw` 样本，不应直接当作受害者 `.cigoues` 构建的完整 IOC 集合。

---

## 16. 局限性与未决问题

1. **缺少受害者对应的确切样本**：现有代码级逆向来自 2022-05-11 的 `gdecwhw` / `b5x8202hy1` 样本；没有取得写着 `.cigoues` 的同一构建。因此，“受害者文件使用完全相同的每文件独立 key/IV、相同 `sub_100015B0` 生成器和相同 CryptoAPI 流程”属于同月共享核心的合理推断，而不是逐字节证明。若存在不同构建，其密钥生成/公钥可能不同；但目前没有公开证据表明存在更弱、可枚举的实现。
2. **本机 `ntdll` 版本限制**：PRNG 对照来自本机 Windows 10 19045 的 `ntdll.dll`。受害机器当年的系统版本未知；样本调用 `RtlRandomEx` 是静态事实，且本机实测证明其返回非种子纯函数。不同版本的具体常量/路径可能不同，但“只靠 tick 重算 key/IV”的方案没有依据。
3. **RSA 私钥缺失**：没有私钥，256 字节尾部无法解出 `key ‖ IV`；177 把公开泄露私钥均不匹配，样本模数也不在其中。
4. **`stage1_preblob.bin` 未归类**：3,621 字节高熵、无有意义字符串、同链式 XOR 无结果；它不在已还原的密钥路径上，但可能属于加载器/配置/其他数据，尚未完全解释。
5. **官方 PDF 版本不确定性**：重新下载的官方 PDF 与 2022-05-19 加密前原件是否完全一致无法证明；这不影响长度和结构核对，但影响“用已知原文块严格确认某个候选 key”的适用性。
6. **公开工具检索的时效性**：截至 2026-12-19，未发现支持 `.cigoues` 或该批 2022-05 样本的可用公开解密器；未来若出现新的私钥泄露或针对该构建的恢复方法，结论可能需要重新评估。

---

## 17. 最终结论与处置建议

### 17.1 对三份 `.cigoues` 文件的最终判断

**目前没有可行的办法解密这三份文件。**

- 密文结构（16 字节对齐正文 + PKCS#7 填充 + 256 字节尾部）与静态还原的 `AES-128-CBC ‖ RSA-2048(key ‖ IV)` 设计一致。
- key/IV 每文件独立生成；`RtlRandomEx` 具有进程全局状态并混合 `RDRAND`，无法从时间戳/tick 枚举密钥。
- 已知官方 PDF 只能用于验证候选密钥，不能用于反推 `2^128` 密钥空间中的 AES 密钥。
- 177 把公开泄露私钥全部不匹配；没有样本内置 RSA-2048 私钥。
- 没有可用的公开 `.cigoues` 解密工具。

### 17.2 现实处置建议

- **保留原件**：三份 `.cigoues` 原件和所有备份都不要覆盖、不重命名、不删除；定期做哈希校验。
- **寻找离线旧备份**：重点查找 2022-05-19 之前的离线备份、旧电脑、NAS/云盘回收站、邮件附件、发给老师/同学/乐队成员的副本、项目自动保存目录、导出音频/MIDI/试听混音等。
- **不要访问勒索信中的链接**，不向攻击者付款或提交文件。
- **可向官方渠道咨询**：例如 KrCERT / KISA 等公布的 Magniber 恢复咨询渠道；但按现有公开资料，2022-05 的 v3 构建没有公开解密工具。
- **防御与复现分析时**：只把所有样本和派生文件放在隔离目录并保持 `.bin` 扩展名；绝不执行 `data/malware/` 下的载荷，也不要运行从 MalwareBazaar 下载的归档。

---

## 18. 参考资料

### 本项目内文档

- [`case-verification.md`](case-verification.md)：面向受害者的核验、公开工具适用范围与恢复说明。
- [`public-research.md`](public-research.md)：Magniber v3 加密方案的一手公开资料调研与证据分级。

### 公开来源

- MalwareBazaar（样本元数据与归档下载，需 API Auth-Key）：<https://bazaar.abuse.ch/> 与 <https://mb-api.abuse.ch/api/v1/>
- NTT SH-SOC Threat Research（公开泄露的 Magniber 密钥仓库）：<https://github.com/NTTSH-SOC/Threat_Research>
- Best Service 官方页面：
  - Emotional Viola：<https://www.bestservice.com/fr/emotional_viola.html>
  - Emotional Cello：<https://www.bestservice.com/fr/emotional_cello.html>
  - Emotional Violin：<https://www.bestservice.com/fr/emotional_violin.html>
- No More Ransom 解密工具目录：<https://www.nomoreransom.org/en/decryption-tools.html>
- Malwarebytes Magniber 分析：<https://www.malwarebytes.com/blog/news/2018/07/magniber-ransomware-improves-expands-within-asia>
- AhnLab Magniber 相关分析：<https://asec.ahnlab.com/ko/1125/>、<https://asec.ahnlab.com/ko/1274/>、<https://asec.ahnlab.com/en/17160/>
- Trend Micro Magniber 分析：<https://www.trendmicro.com/vinfo/gb/security/news/ransomware-spotlight/ransomware-spotlight-magniber>
- KrCERT 官方指南：<https://www.krcert.or.kr/kr/bbs/view.do?bbsId=B0000030&menuNo=205027&nttId=70080>
- KISA 恢复目录/公告：
  - <https://seed.kisa.or.kr/kisa/adverse/SearchRansomware.do?pageIndex=16>
  - <https://seed.kisa.or.kr/kisa/Board/180/detailView.do>
- 火绒 Magniber 报告：<https://www.huorong.cn/document/tech/vir_report/857>

### Windows SDK 与系统 DLL 依据

- Windows SDK `um/wincrypt.h`：
  - `KP_IV = 1`
  - `KP_MODE = 4`
  - `CRYPT_MODE_CBC = 1`
  - `CRYPT_MODE_ECB = 2`
- 本机 `%SystemRoot%\System32\ntdll.dll` 的临时只读副本（不随仓库分发）：用于 `RtlRandomEx`、`RtlUniform`、`RtlpInitRandomExVector` 的静态反编译对照。具体反编译摘录位于 `evidence/ida/ntdll_rtlrandom.c` 与 `evidence/ida/ntdll_random_init.c`。
