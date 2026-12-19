# Magniber v3（2021–2023 shellcode 世代）文件加密方案：一手资料调研

> 返回 [项目首页](../README.md) · 本案核验见 [`case-verification.md`](case-verification.md) · 完整静态分析见 [`static-analysis.md`](static-analysis.md)。

> 说明：本文是公开资料调研分册，保留调研时的证据评级与来源；其中提到的外部资料、样本和攻击者基础设施仅作研究记录。仓库不包含任何恶意样本、受害者密文或官方 PDF。

- 调研日期：2026-12-19（只读调研：未运行任何恶意样本，未向任何在线服务提交文件）
- 服务对象：2022-05-19 被加密、扩展名 `.cigoues`、勒索信 `README.html` 的一批文件（本仓库案例涉及其中三份 Kontakt 手册 PDF；文件本身不随仓库分发）
- 世代约定（本文沿用）：**v1** = 2017 `.kgpvwnr` 固定密钥版；**v2** = 2018–2019 混合加密版（GetTickCount 种子的 MPRNG + RSA2048-OAEP）；**v3** = 2021-04 起 Magnitude EK 投放的 native x64 shellcode 核心，历经 2021-11 PrintNightmare/CVE-2021-40444、2022-01 APPX、2022-02～05 MSI、2022-07 CPL、2022-09 JS/JSE、2023 MSI（CVE-2023-24880）等投放方式变化。

## 0. 阅读说明：证据分级

| 标记 | 含义 |
| --- | --- |
| 【A】 | 代码级证据：反编译/反汇编/动态 dump 可见，本文附原文引用 |
| 【B】 | 分析师陈述：有结论但未展示对应代码 |
| 【C】 | 本次推断：基于 A/B 与受害者实测事实的推理 |
| 未找到 | 本轮检索未发现公开来源，不做猜测 |

一个必须先纠正的前提：**v3 的加密核心不是 .NET 程序**。.NET 只在 2022-09 之后的 JS/JSE 投放中作为 GadgetToJScript 风格的加载器出现，作用是解码 shellcode 并注入其他进程【A：HP Wolf Security 2022-10-13】。所有公开分析中都没有出现 `RijndaelManaged`/`AesManaged` 等 .NET 加密类（未找到）。

## 1. 结论速览

| # | 问题 | 结论 | 证据 | 来源 |
| --- | --- | --- | --- | --- |
| 1 | 算法 / 密钥长度 / 模式 / 填充 / 实现类 | AES-128-CBC，PKCS#7 填充，分块 0x100000（1 MiB）逐块加密回写；**每个文件独立 key + IV**。实现分两代：2021 版用 CryptoAPI `CryptEncrypt`；2022 版（hasherezade 样本）为自写 AES-NI 实现（`AESKEYGENASSIST`/`AESENC`/`AESENCLAST`），不用 CryptoAPI，也不用 .NET。NTT 的 VB2023 幻灯片写 "AES-256-CBC"，与代码级证据冲突，见 §2.1 | A + B | hasherezade 2023；Avast 2021；SpiderLabs 2021；SunsetR 2021；Huorong 2022；NTT VB2023 |
| 2 | 密钥生成方式与 RNG 来源 | 每文件生成 16 字节 key + 16 字节 IV，共 32 次自定义 PRNG 调用。2021 版：`GetTickCount` + `RtlRandomEx`（每文件 640 次），字节范围 0x03–0xFC；2022 版：`NtQueryPerformanceCounter` 从 100 项硬编码 DWORD 表取索引，字节范围 1–254，实测只有 67 种取值（67^16 ≈ 1.65e29）。**2022-05 MSI 批次具体用哪一版 PRNG：未找到**针对该批次样本的代码级描述 | A | Avast 2021；hasherezade 2023 |
| 3 | IV 是否随机 / 存放位置 | 每文件随机生成（与 key 同一 PRNG），**不以明文存放**，只在文件尾 256 字节 RSA 块内与 key 一起被封装。与 v1（IV 明文放文件头 16 字节）不同 | A | hasherezade 2023；Avast 2021；KISA 2019（v1 对照） |
| 4 | 密钥封装 | RSA-2048（n 为 256 字节，e = 0x10001），公钥硬编码于样本（Habr 称 Base64 存于核心）。填充块结构为 PKCS#1 v1.5 type 2：`00 02 ‖ 非零填充 ‖ 00 ‖ key(16) ‖ IV(16)`，本次用 hasherezade 公布的 n/m/c 复算 `m^e mod n == c` 成立。封装结果作为 **256 字节 trailer 追加在密文末尾**。trailer 写入文件的字节序（大端/小端）公开资料未明确 | A + C | hasherezade 2023；Habr 2023；SunsetR 2021 |
| 5 | 扩展名生成 | **每个样本/批次硬编码一个**（shellcode 内明文字符串），同一样本的所有受害者共用；不是逐文件、不是运行时 `System.Random`。示例：`vieijibfm`、`dihlxbl`（= 互斥体名）、`.rfguxgmap`、`.vasqdyc`、`.mhkgchqs`。`.cigoues` 本身：**未找到**任何公开记录 | A + B | hasherezade 2023；SunsetR 2021；NSFOCUS 2022；HP 2022；BleepingComputer |
| 6a | MDPI 2021 论文（v2）的缺陷 | MPRNG 以 `GetTickCount` 为种子，feedback 被 `0x11ee0fff` 掩码只剩 20 bit；tick 在生成期间几乎不变；勒索信中的受害者 ID 可作校验基准 → 枚举 FEK 候选 + padding 校验 + NIST 随机性测试恢复密钥。**仅适用于 v2**，v3 换了 PRNG 与封装方式 | A（论文给出算法伪码） | MDPI Electronics 2021 |
| 6b | 已发表的 v3 密码学缺陷 | 仅 PRNG 弱（表驱动、非 CSPRNG），但 67^16 仍不可穷举；2021 版另有 "文件大小为 1 MiB 整数倍则丢失 RSA 块" 的 bug；RSA 公钥按样本硬编码（同批受害者共享一把私钥）。**未找到**任何对 v3 AES/RSA 本身的公开破解 | A + B | hasherezade 2023；Avast 2021 |
| 6c | 声称支持 v3 的解密器 | 公开工具仅有 KISA（`.kgpvwnr`，v1）和 AhnLab 2018 工具（旧扩展名，2019-10 停更，官方声明因加密方式改变不再支持）。BleepingComputer 2022–2024 专题至 2024-07 仍结论 "无法解密"。NTT 在 VB2023 展示了 PoC 解密器并公开 177 把泄露私钥，但对应 **2023 年**批次（php_leak.csv 时间 2023-01-09～2023-07-09）。ESET/Bitdefender/Kaspersky/Avast/Emsisoft：**未找到** Magniber 工具 | B + 数据 | KISA；AhnLab；BleepingComputer；NTT GitHub |
| 7 | v3 RSA 公钥模数是否公开 | 仅 hasherezade 公布了 **1 个样本**（扩展名 `vieijibfm`）的完整 n；NTT 公布 177 把 **私钥**（.der，可推出模数）但未标注对应扩展名/批次，且属 2023 年。2022 年批次的模数列表：**未找到** | A + 数据 | hasherezade 2023；NTT GitHub |

## 2. 详细证据

### 2.1 算法、密钥长度、模式、填充与实现（问题 1）

**2022 版核心 —— 自写 AES-NI，AES-128-CBC**【A】hasherezade，2023-03-30，<https://hshrzd.wordpress.com/2023/03/30/magniber-ransomware-analysis/>
分析样本："7bb15a442a5aed5b2fa47eef3bc292e9 – Original sample: the MSI installer / 796eb864005f3393c3adce70dc31d6ba – the Magniber DLL / 882a21d7c07b3997d87e970f30110243 – the Magniber's injector (shellcode#1) / a841c3bf69df48f7b796752d7c86bc38 – the Magniber's core (shellcode#2)"；"the sample described here is not new: it has been discovered in 2022"。
- "Instead of using a common implementation that works at a higher abstraction level (and i.e. leverage some of the known libraries, or Windows Crypto API as the old Magniber did) authors made a bold choice to go for a low-level one, via the (relatively) new Intel instructions for AES encryption (AES-NI extension)."
- "We can see the AES-NI instruction AESKEYGENASSIST used in order to prepare the AES context." … "encrypted by consecutive AES rounds, using the instruction AESENC. At the end, an instruction AESENCLAST is used to finalize the encryption."
- "Both AES key and IV are 16 bytes long, which makes it AES 128."
- "By supplying the dumped data to CyberChef, we can confirm that it is a valid implementation of AES 128, and the used mode is CBC."
- 函数原型（gist <https://gist.github.com/hasherezade/6662b534d08786ddf1ba73457d4b94fe>，偏移相对 shellcode#2，样本 3a2b8ef6…）：
  ```c
  // function encrypting the file:
  __int64 __fastcall encrypt_file(WCHAR* filename);
  // function perfoming the RSA encryption with the given parameters:
  void* __fastcall protect_by_assymetric_crypt(
      DWORD* out_buf, DWORD* padded_data_M,
      DWORD* rsa_pub_e, int rsa_pub_e_size,
      DWORD* rsa_pub_n, unsigned int rsa_pub_n_size);
  // _encrypt_file = g_Shellc + 0x4B30; _protect_by_assymetric_crypt = g_Shellc + 0x1980;
  ```

**2021 版核心 —— CryptoAPI `CryptEncrypt`，AES-128-CBC，PKCS 填充由 CryptoAPI 完成**【A】Avast Threat Labs（Jan Vojtěšek），2021-07-29，<https://www.gendigital.com/blog/insights/research/magnitude-exploit-kit-still-alive-and-kicking>
- "Magniber then reads the input file by chunks of up to `0x100000` bytes, continuously encrypting each chunk in CBC mode and writing it back to the input file."
- "When the last chunk is encrypted, Magniber sets the `Final` parameter of `CryptEncrypt` to `TRUE`, so CryptoAPI can add padding and finalize the encryption."
- SpiderLabs/Cybereason 2021-09 同样描述：<https://www.cybereason.com/blog/threat-analysis-report-printnightmare-and-magniber-ransomware>："For each file being encrypted, Magniber first generates two random arrays of 16 bytes. The first byte array is an AES symmetric encryption key and the second is an IV. … each data block is 1048576 bytes in size." … "by setting the parameter final of the CryptEncrypt CryptoAPI function to 1"。
- SunsetR 2021-11-21（中文逆向，含调试截图）<https://www.cnblogs.com/SunsetR/p/15584821.html>："加密前通过随机函数，生成2个包含16字节的数组。第一个数组为：AES密钥，第二个数组为IV向量。" "每次加密的数据大小为0x100000字节"。

**其他一致性陈述（无代码）**【B】
- Huorong 2022-08-03（CPL 批次）<https://www.huorong.cn/document/tech/vir_report/857>："通过 AES-128加密算法（对称加密）对文件进行加密，并且通过 RSA-2048加密算法（非对称加密）来对 AES算法的密钥进行加密"。
- CyCraft Japan（MWS 2022，2022-12，台湾 2022-06 起 MSI 案例）<https://www.iwsec.org/mws/2022/files/MWS2022_post_CyCraft_jp.pdf>："ファイルの暗号化はAES128 CBCモード、IV、AES共通鍵は乱数で作成し、RSA公開鍵で暗号化。" 流程图标注 "Crypt API Obj CryptEncrypt (AES暗号化)"、"Crypt API Obj CryptEncrypt (RSA暗号化)"、"AES128 Key + IV (結合)"、"RSA Public Key CryptSetKeyParam (マルウェア内に埋め込み)"。注意：其 "CryptoAPI" 标注与 hasherezade 的 AES-NI 自实现结论**不一致**，CyCraft 未展示代码。
- Habr/FirstVDS 2023-04-24 <https://habr.com/ru/companies/first/articles/730634/>：结论 "Magniber использует достаточно простой алгоритм шифрования, а именно AES-128 в режиме CBC"（该文声称 No More Ransom 上有可用解密器，此说法错误，见 §2.6）。
- NSFOCUS 2022-10-24（JS 批次）<https://www.secrss.com/articles/48259>：步骤 "4. 随机生成AES加密所需要的Key和IV；5. 使用AES CBC模式对当前文件进行加密；6. 使用内置的RSA公钥对AES的Key和IV进行加密并将加密结果追加到文件结尾"；其 "关键 API" 列表含 `CryptAcquireContextW、CryptGenRandom、CryptImportKey、CryptSetKeyParam、CryptEncrypt`【B，无代码】。
- **NTT VB2023 幻灯片** <https://virusbulletin.com/uploads/pdf/conference/vb2023/slides/Slides-Magnibers-Missteps.pdf>："Random AES-256-CBC"【B，仅示意图标签，无代码】。与 2021、2022 两代代码级证据（16 字节密钥）冲突；可能是 2023 批次改动，也可能是笔误，**无法从公开资料裁定**。对受害者而言：AES-128 与 AES-256 的密文长度、padding、256 字节 trailer 完全相同，仅凭密文无法区分；拿到私钥后看解封出的 key 长度（16 或 32 字节）即可判定。

### 2.2 密钥生成与 PRNG（问题 2）

**2022 版（hasherezade 样本）**【A】
- 原型："`__int64 __fastcall make_pseudo_random(unsigned int min, unsigned int max);`"
- "The function comes with a table of 100 pseudorandom DWORDs. Then, a simple algorithm making use of `NtQueryPerformanceCounter` is executed, in order to select a random index from this table. Basing on the value from the table at this index, and the given min and max values, the final pseudorandom value is calculated. In case if the calculated value failed to fit in the range, a new attempt is made recursively."
- "the random value is selected in fact from the hardcoded table. So, if we consider that our random value must be of size 1 byte, then, instead of the typical range of 255 options to select from, the range of options narrows down to 100 which is the table size."
- "Both AES key and IV are 16 bytes long … The range from which the values are selected is 1 to 254" … "this set has only 67 elements (unlike 255 …)"：
  `{ 5, 9, f, 13, 15, 1d, 20, 23, 2f, 31, 33, 35, 37, 39, 3d, 3f, 41, 45, 47, 49, 4b, 55, 59, 5b, 5d, 61, 62, 63, 64, 69, 6b, 6c, 6f, 72, 79, 7e, 7f, 81, 83, 87, 8f, 90, 91, 93, 97, 99, 9d, 9f, a1, a7, ab, af, b3, c1, c3, cb, cd, d5, e1, e5, e7, e9, eb, f3, f4, f7, fb }`
- "we are selecting 16 values out of the 67 elements set, which gives 67^16 permutations. It gives 1.6489096e+29. So, although the key is a bit weakened, it is still impossible to brutforce."
- "neither `GetTickCount`, nor `NtQueryPerformanceCounter` is a cryptographicaly secure source of entropy. In both cases, the values generated are incremental, not random, and relative to the system start. Yet, `GetTickCount` has lower resolution, so finding the initial value that started the series (seed) is much easier."

**2021 版（Avast）**【A】
- "This function is used to generate a single random byte and it is called 32 times per encrypted file (16 times to generate the AES-128 key and 16 times to generate the IV)."
- "The problem lies in the `RtlRandomEx` function, which gets called 640 times (2 * 10 * (16 + 16)) per each encrypted file. … And even that wouldn't be possible on newer CPUs and Windows versions, because `RtlRandomEx` there internally uses the `rdrand` instruction".
- "it only chooses to generate bytes from the range `0x03` to `0xFC`, effectively reducing the size of the keyspace from 256^16 to 250^16."

**对 2022-05 批次的不确定性**【C】CyCraft 幻灯片注明随机数函数 "ランサムウェアの時期により、関数に若干変化あり"（随时期略有变化）。时间线上，2021-07/09 的分析对应 `RtlRandomEx` 版，hasherezade 的样本会向其他进程注入（ASEC 称 2022-06-14 起才注入运行中进程），因此她的样本很可能晚于 2022-05。**2022-05-07 MSI 批次（加密在 msiexec.exe 内完成，ASEC）的 PRNG 是哪一版：未找到代码级描述。** 两版的共同点：每文件独立 key+IV，字节取值受限但熵仍远超可穷举范围。

### 2.3 IV（问题 3）

- 【A】hasherezade："The aforementioned function is used … for the generation of AES key and IV used for files encryption" → IV 与 key 同源、逐文件随机；"Both AES key and IV are 16 bytes long"。
- 【A】Avast 2021："generates a random 128-bit AES key and IV using the PRNG discussed above"；"encrypts the AES key and IV using a public RSA key embedded in the sample and appends the result to the encrypted file"。
- 【A】NSFOCUS 流程（2022-09 批次）："随机生成AES加密所需要的Key和IV … 使用内置的RSA公钥对AES的Key和IV进行加密并将加密结果追加到文件结尾"【B，流程描述】。
- 结论：IV **不**以明文写入文件（对比 v1：KISA 2019 报告 "Magniber에 감염된 파일의 제일 처음 16바이트는 IV 값이며"——v1 把 IV 明文放在文件头 16 字节，见 §2.6）。
- 【C】受害者实测 "相同的首个明文块 → 不同的首个密文块、无 IV/密钥流复用" 与 "逐文件随机 key + 逐文件随机 IV 的 CBC" 完全一致，同时排除 v1（固定 key/IV）与任何 ECB 模式。

### 2.4 密钥封装与 256 字节 trailer 布局（问题 4）

**参数**【A】hasherezade（dump 自 `protect_by_assymetric_crypt`，缓冲区需反转字节序后按大端读取）：
- e = `10001`（65537）
- n（256 字节，RSA-2048，大端 hex）：
  `c6c2f73c03463d1b4e3ea903bb4d3a6ccbf388cf535b43cb7517978a73c6880146bacd6569bfef20f00ab2a7996d3c87f1a52194c1531f8cb6693d7ed0d4a4ba63d1378e0faf4bb5714e58d07e64a02f4d1643fa9f5119b3995d7c7d66e06206d3cd1c63765e256484a1dc1e0984e676e348aaa7c366e2289f3c81645b6a043d92e7bfe96539c3f653fa70961115a5507576e73194537ce65abb75197a6f213be0db42cb9fc7d2048070e883d5351ea740efd6428c2e5edef0c951fe800f6b0b16133e2bf1e212d9588b184777b22f8353d6a9749918e2ec1436d16abd5c0077ae7f52267be90402a8e11253506cb8342dda11bdc6c4b7d91902169b32b41f15`
- 原文描述："The algorithm used to protect them seems to be a custom implementation of RSA" / "The ransomware uses attacker's public key that is hardcoded in the binary" / "Once the buffer containing the AES key and IV is passed to the function, the random padding is appended to it" / "After the encrypted chunks of the file are being written, there is yet another call to `NtWriteFile`. This time it is used to save the encrypted AES key and IV."
- Habr 2023【B】："вот ключ RSA жестко задан в коде самого ядра Магнибер и закодирован в обычный Base64"。

**本次独立复核**【C】用 Python 标准库对 hasherezade 公布的 n、m、c 复算：`pow(m, 0x10001, n) == c` 为 **True**（n 2048 bit）。解析 m 的大端 256 字节：
- 偏移 0 = `00`，偏移 1 = `02`，偏移 2–222 共 221 字节全部非零（随机填充），偏移 223 = `00`，偏移 224–255 共 32 字节 = `key ‖ IV`，且这 32 字节全部落在上述 67 元素集合内：
  - key = `f79339abe18164137eaf7f3137b3cb6c`
  - IV = `e7633d05b34bb38f626b59e96109f333`
- 即填充块是标准 **PKCS#1 v1.5 type 2（加密）格式** `00 02 ‖ PS ‖ 00 ‖ M`，M = 32 字节放在块的末尾。这是对 hasherezade 文中 "random AES key + IV (highlighted) + padding" 的精确化；与 v2 的 "RSA2048-OAEP"（MDPI）不同。

**对受害者文件的意义**【C】
- trailer = 256 字节 RSA 密文，位于 PKCS#7 填充后的 AES 密文之后。本案三份文件的增量 272 / 262 / 270 = (16 / 6 / 14) + 256，与 "PKCS#7 填充到 16 字节边界 + 256 字节 RSA-2048 块" 逐一吻合（见 [`case-verification.md`](case-verification.md) 与 [`evidence/verification.json`](../evidence/verification.json)）。
- 若日后得到私钥：对 trailer 做RSA 私钥运算后应得到 `00 02 … 00 ‖ key ‖ IV`，取末尾 32 字节即可。**trailer 在文件中的字节序（大端或小端）公开资料未明确**（hasherezade 仅说 dump 的缓冲区需反转），实际操作时两种序都要试。
- 私钥来源判断：同一批次（同一 locker/样本）共用一把 RSA 密钥（"since the malware doesn't generate a new keypair per each victim, and only uses the RSA key hardcoded in the sample, it may be possible to reuse the private key once purchased from the attacker"【A/B】hasherezade）。NTT 称投放端 "A different locker is delivered every 15 min"，每把私钥约覆盖 6 名受害者【B】。

### 2.5 扩展名生成（问题 5）

- 【A】hasherezade：FLOSS 从 shellcode 提取到明文字符串 `vieijibfm`；"In case of the currently analyzed sample, the added extention is '`vieijibfm`'"；勒索信 `README.html`。
- 【A】SunsetR 2021-11："创建名为"dihlxbl"的互斥体对象保证单实例运行，该互斥体名称同时也是后面被加密文件的后缀名"。
- 【B】NSFOCUS 2022-10：".rfguxgmap"；Habr 2023-04：".vasqdyc"；SecPulse 2023-03（.mhkgchqs，某中文厂商译文）<https://www.secpulse.com/archives/198476.html>；HP Wolf 2022-10："The encrypted file is then renamed with another file extension that is unique to each Magniber sample. The ransomware file extension is identical to the URL path in the ransom note."
- 【B】BleepingComputer 专题首帖："Magniber extensions are randomly generated and typically different for each victim."（指攻击者投放时随机生成，非受害者机器上逐文件生成。）
- 结论：扩展名 = 样本内硬编码字符串，运行时只做追加（`NtSetInformationFile`，CyCraft 流程图）；**生成器（构建端）算法未公开：未找到**。BleepingComputer 2026-08 的帖子显示 2024 年批次出现 `.ag.kinla` 这类双段扩展名。
- `.cigoues`：在 BleepingComputer 示例、AhnLab 后缀表（305 行，见 [`case-verification.md`](case-verification.md)）、id.provendata 列表（200+ 个 2022–2024 扩展名）中均**未找到**。这与 "每批次随机、很少重名" 的规律相符，不构成反证【C】。

### 2.6 弱点与恢复可能性（问题 6）

**6a. MDPI 2021 论文（仅 v2）**【A】Lee, Park, Kim, "Magniber v2 Ransomware Decryption: Exploiting the Vulnerability of a Self-Developed Pseudo Random Number Generator", *Electronics* 10(1):16，2020-12-24，<https://www.mdpi.com/2079-9292/10/1/16>
- v2 方案："The FEK and IV are concatenated and encrypted with RSA2048-OAEP"；"File encryption is performed by the encryption algorithm AES128 using the Cipher Block Chaining (CBC) mode of operation and PKCS#7 padding"；"The encrypted file is created by concatenating C to C′"。
- PRNG 种子与输出字符集："MPRNG is seeded by the output of GetTickCount and outputs a random string composed of ASCII characters from '0' to '9' and 'a' to 'z'. As MPRNG internally calls the GetTickCount function twice while generating each one-byte random character, it calls the GetTickCount function 2n times when deriving an n-byte random string."
- 缺陷一（20 bit 状态）："In Step 9, the feedback uses only 20 bits due to masking with 0x11ee0fff. This vulnerability reduces the attack complexity of acquiring feedback, which can accelerate the FEK recovery, from 2^32 to 2^20."
- 缺陷二（tick 几乎不变）："we have observed that the number of tick changes is zero or very small. That is, an n-byte random string can be recovered after significantly fewer guesses than intended by the MPRNG developer."
- 缺陷三（勒索信暴露受害者 ID 作为校验基准）："Using the known victim's ID included in the ransom note … the feedbacks can be guessed by estimating the ticks alone."
- Algorithm 1 核心行（原文）：`6: feedback ← G ⊕ 1` / `7: tick ← GetTickCount()` / `8: feedback ← (tick + feedback + (tick + feedback)…` / `9: feedback ← (feedback mod 0x3e8) & 0x11ee0fff` / `10: r ← m + feedback mod (M − m + 1)`。
- 验证与耗时："we employed padding verification and the statistical randomness tests of … NIST SP800-22"；"When the tick did not change … each FEK_i was recovered in 0.140 s at most"；"the maximum recovery time … took 56 min"；"a one-tick and two-tick change in the FEK_i derivation increased the recovery time to 14 h and 41 h per FEK_i, respectively"。
- 适用性【C】：论文对象是 2017–2019 的 v2（`GetTickCount` 低分辨率、36 字符集、RSA-OAEP）。v3 的 2022 版 PRNG 改为 `NtQueryPerformanceCounter`（微秒级）+ 硬编码表，且 v3 的勒索信没有 v2 那种由密钥 PRNG 派生、可当校验基准的受害者 ID——2021 版的标识符 "generating an identifier from the victim's computer name and volume serial number"（Avast 2021【A】），2022 版 `README.html` 中的个人页面地址前缀 "generated per attack"（hasherezade【B】），来源均与密钥 PRNG 无关（2022-05 批次的标识符算法：未找到）。论文方法**不能直接迁移**；针对 v3 PRNG 的种子恢复攻击：**未找到**任何发表。

**6b. 已发表的 v3 缺陷**
- 【A/B】hasherezade：PRNG 非密码学安全、67 种取值，但 "still impossible to brutforce"。
- 【B】Avast 2021（`RtlRandomEx` 版）："we believe there is no reasonably efficient method to attack it"。
- 【A】Avast 2021 的 1 MiB bug："This bug affects all files with a size that is a multiple of `0x100000` (1 MiB) … it never calls `CryptEncrypt` with `Final=TRUE`, so the encrypted files end up with invalid padding. The second, much bigger, problem is that Magniber also does not append the RSA-encrypted AES key"。【C】本案三份文件大小均非 1 MiB 整数倍，且 trailer 存在、padding 长度正确，**不受此 bug 影响**；若 2022-05 批次仍含此 bug，也只影响恰好 1 MiB 整数倍的文件。
- 【A/B】RSA 公钥按样本硬编码（§2.4）→ 同批受害者共享一把私钥。
- 【B + 数据】NTT Security Holdings，VB2023 "Magniber's missteps: because even spiders trip over their own web"，<https://virusbulletin.com/conference/vb2023/abstracts/magnibers-missteps-because-even-spiders-trip-over-their-own-web/>：配置错误的服务器泄露投放 PHP、约 89,000 名受害者日志与 RSA 私钥。幻灯片："The RSA private key exposed when someone paid the ransom / We have collected 177 keys"；"PHP script: A different locker is delivered every 15 min … Every key can roughly decrypt 6 victims"。摘要："We also discover RSA private keys essential for decryption, provide a proof-of-concept decryptor and analysis of key exposure rates."
  - GitHub <https://github.com/NTTSH-SOC/Threat_Research/tree/main/Magniber>，README："The "keys\" folder contains leaked private RSA keys collected during the research that may help in decrypt victim´s encrypted files."（`keys/` 内为 `<md5>.der`，每个约 1190 字节，与 RSA-2048 私钥 DER 体积一致【C：仅看目录元数据，未打开】）。
  - 时间范围【数据】`php_leak.csv` 的 first_seen 覆盖 2023-01-09 ～ 2023-07-09；NTT 自述跟踪约 6 个月、2023-10 公开。**这些私钥对应 2023 年 locker，不覆盖 2022-05 批次**【C】。BleepingComputer 专题（至 2024-07）未提及这些密钥能解 2022–2024 受害者文件。

**6c. 解密器覆盖情况**
- KISA "Ransomware Decryption Tool User Manual – Magniber"（2019-09）<https://seed.kisa.or.kr/async/MultiFile/download.do?FS_KEYNO=FS_0000000300&MNK=MN_0000001279>："This decryption tool decrypt the infected files of the Magniber Ransomware variant(file extension : .kgpvwnr)"；"Not all variants of Magniber Ransomware infection files are restored. It is only decryptable if infected with the .kgpvwnr extension"。No More Ransom 收录的即此工具。
- AhnLab ASEC 2018-04-11 <https://asec.ahnlab.com/en/17160/>："magniber.db … continuously updated until it was expired in October 2019"；"※ Update on Magniber ransomware decrypt tool is no longer supported due to change in encryption method of ransomware."
- KISA 分析报告（公开可得的仅 v1 与 "Magniber2"）：2019-07 报告 <https://seed.kisa.or.kr/async/MultiFile/download.do?FS_KEYNO=FS_0000000239&MNK=MN_0000001279>（`.kgpvwnr`，CryptoAPI，PLAINTEXTKEY BLOB 内硬编码 AES-128 key `tcHa16q59aBeqt65`、IV `N3ii3Ne9O10VC5LU`，"0x660E은 AES-128"，"제일 처음 16바이트는 IV"）；"Magniber2 랜섬웨어 암호기능 분석 보고서"（2019-12-18）<https://seed.kisa.or.kr/kisa/Board/76/detailView.do>；k-knowledge 目录记录 <https://k-knowledge.kr/srch/read.jsp?id=288222297>（标注 2022-09-14，但目录结构与 2019 报告相同，推断为同一文件【C】，正文无法抓取）。**针对 2021–2023 shellcode 世代的 KISA 报告：未找到。**
- BleepingComputer "Magniber 2022-2024 Ransomware Support Topic" <https://bleepingcomputer.com/forums/t/771427/>：2022-09-21 "Magniber is not decryptable without paying the ransom … unless they are leaked or seized"；2024-01-23 "Still nothing new to report"；2024-07-25 "The criminal's master private key is needed for decryption. Without the criminal's master private key, decryption is impossible." 首帖另记："the decryptor [AhnLab] no longer is supported for new extensions due to changes in the encryption method"。受害者反馈 Emsisoft/ID Ransomware 无法识别 2022 变种（"it said that it could not identify the ransomware used"）。
- 第三方聚合（Vexday、alternat0r 列表）只列出 KISA 工具，并注明 "Does not decrypt the other Magniber variants, only the one that adds the .kgpvwnr extension"。
- ESET、Bitdefender、Kaspersky、Avast、Emsisoft、Trend Micro 的公开解密器目录：**未找到** Magniber 条目。
- NTT 的 PoC 解密器：仅演示，**未公开发布为工具**（未找到下载）；可用的只有 GitHub 上的私钥文件。

### 2.7 v3 RSA 模数的公开情况（问题 7）

- 【A】hasherezade 公布了 1 个样本（扩展名 `vieijibfm`，MSI 7bb15a44…）的完整 n（见 §2.4）——这是目前唯一在分析文章中公开的 v3 模数。
- 【数据】NTT 的 177 把私钥（DER）可导出对应模数，但仓库未标注扩展名、批次或投放时间；按 §2.6 判断属 2023 年。
- 【B】Cipher Tech Solutions 的 ACCE 工具（2023-08-24 发布说明 <https://www.ciphertechsolutions.com/acce-release-notes-v2-2-20230824/>）可从 Magniber 各变体中提取 "an RSA public key"，说明模数可从样本离线提取；但厂商未公开密钥列表。该说明还指出 2023-01-31 之后编译的样本改用了新的字符串加密方式。
- **2022 年各批次模数列表：未找到。**

## 3. 与受害者实测事实的对照【C】

| 受害者实测 | 公开资料中的 v3 方案 | 是否一致 |
| --- | --- | --- |
| 密文 = PKCS#7 填充后的明文 + 256 字节高熵尾部 | AES-CBC + CryptoAPI/自写 PKCS 填充；RSA-2048 块（256 B）经 `NtWriteFile` 追加在密文之后 | 一致；增量 272/262/270 B 逐文件吻合 |
| ECB 已排除 | CBC（所有来源一致） | 一致 |
| 无密钥流/IV 复用；相同首明文块 → 不同首密文块 | 逐文件随机 key + 逐文件随机 IV | 一致，并排除 v1 的固定 key/IV |
| 尾部 256 字节无可识别结构 | 尾部是 RSA 密文 `c = m^e mod n`，结构只有私钥持有者可见 | 一致，无法从密文判定字节序或 AES-128/256 |
| 时间 2022-05-19 | ASEC：2022-05-07 批次为 MSI、在 msiexec.exe 内加密；Huorong/NSFOCUS 亦记 "2022年5月伪装成 Windows 更新 (.msi)" | 一致，属 MSI 投放 wave |

## 4. 对数据恢复评估的直接含义【C】

1. **没有可用的公开解密工具，也没有已发表的 v3 密码学破解。** PRNG 虽弱，但 67^16（或 250^16）的组合空间与微秒级种子使密钥枚举不可行；MDPI 方法依赖 v2 特有的 1 ms 级 tick 与 36 字符集，不适用于 v3。
2. **唯一现实的密码学路径是获得该批次的 RSA 私钥。** 途径：(a) 同批次其他受害者曾付款并公开私钥；(b) 执法/研究机构接管基础设施（NTT 2023 的泄露只覆盖 2023 年 locker）。
3. **若能找回当年的 MSI 样本**（浏览器下载记录、备份、杀毒软件隔离区/日志），可离线提取硬编码的 RSA 公钥模数（ACCE 或手工），与 hasherezade 公布的 n 及 NTT 私钥比对；若与 NTT 某把私钥匹配，即可用该私钥解封 trailer。比对只涉及公钥运算，无需运行样本。
4. **解封时的检查点**：RSA 私钥运算后应得 `00 02 ‖ 非零填充 ‖ 00 ‖ key ‖ IV`（标准 PKCS#1 v1.5 type 2），末尾 32 字节为 key/IV（若为 AES-256 则应为 48 字节、填充相应缩短）；trailer 字节序两种都要试；用任一文件的 PKCS#7 填充合法性 + 已知文件头验证。
5. 持续关注：No More Ransom（KISA 条目）、BleepingComputer 2022–2024 专题、NTTSH-SOC/Threat_Research 仓库。

## 5. 来源清单

| 来源 | 日期 | 级别 | URL |
| --- | --- | --- | --- |
| hasherezade, "Magniber ransomware analysis: Tiny Tracer in action" | 2023-03-30 | A | https://hshrzd.wordpress.com/2023/03/30/magniber-ransomware-analysis/ |
| hasherezade gist（函数原型 / 偏移） | 2023-03-28 | A | https://gist.github.com/hasherezade/6662b534d08786ddf1ba73457d4b94fe |
| Avast Threat Labs (Jan Vojtěšek), "Magnitude Exploit Kit: Still Alive and Kicking" | 2021-07-29 | A | https://www.gendigital.com/blog/insights/research/magnitude-exploit-kit-still-alive-and-kicking |
| SpiderLabs/Cybereason, "PrintNightmare and Magniber Ransomware" | 2021-09 | A | https://www.cybereason.com/blog/threat-analysis-report-printnightmare-and-magniber-ransomware |
| SunsetR, "【逆向】Magniber 勒索软件样本分析" | 2021-11-21 | A | https://www.cnblogs.com/SunsetR/p/15584821.html |
| OALABS, Magniber triage（2022-05 MSI 样本，raw syscalls） | 2022-05-06 | B | https://research.openanalysis.net/magniber/malware/research/syscalls/ransomware/2022/05/06/MagniberRansomware.html |
| ASEC, "Rapidly Evolving Magniber Ransomware"（批次时间表） | 2022-10-11 | B | https://asec.ahnlab.com/en/40422/ |
| ASEC, "Magniber Disguised as Normal Windows Installer (MSI)" | 2022-02-22 | B | https://asec.ahnlab.com/en/32226/ |
| 火绒, "Magniber勒索病毒新变种" | 2022-08-03 | B | https://www.huorong.cn/document/tech/vir_report/857 |
| HP Wolf Security (Patrick Schläpfer), JS 投放分析 | 2022-10-13 | A（加载链） | https://threatresearch.ext.hp.com/magniber-ransomware-switches-to-javascript-targeting-home-users-with-fake-software-updates/ |
| NSFOCUS CERT NS-2022-0026（安全内参转载） | 2022-10-24 | B | https://www.secrss.com/articles/48259 |
| CyCraft Japan, MWS 2022 poster（台湾案例） | 2022-12 | B | https://www.iwsec.org/mws/2022/files/MWS2022_post_CyCraft_jp.pdf |
| Habr/FirstVDS, "Первый MSI вымогатель: Magniber… Часть 2" | 2023-04-24 | B | https://habr.com/ru/companies/first/articles/730634/ |
| SecPulse, 2023 MSI 变种（.mhkgchqs） | 2023-03-31 | B | https://www.secpulse.com/archives/198476.html |
| Google TAG, SmartScreen bypass（2023 MSI 投放） | 2023-03-14 | B | https://blog.google/threat-analysis-group/magniber-ransomware-actors-used-a-variant-of-microsoft-smartscreen-bypass/ |
| NTT, VB2023 摘要 / 幻灯片 / GitHub 仓库 | 2023-10 | B + 数据 | https://virusbulletin.com/conference/vb2023/abstracts/magnibers-missteps-because-even-spiders-trip-over-their-own-web/ ；https://virusbulletin.com/uploads/pdf/conference/vb2023/slides/Slides-Magnibers-Missteps.pdf ；https://github.com/NTTSH-SOC/Threat_Research/tree/main/Magniber |
| Cipher Tech Solutions, ACCE release notes | 2023-08-24 | B | https://www.ciphertechsolutions.com/acce-release-notes-v2-2-20230824/ |
| Lee, Park, Kim, MDPI Electronics 10(1):16（v2 解密） | 2020-12-24 | A | https://www.mdpi.com/2079-9292/10/1/16 |
| KISA, Magniber 解密工具手册 / 2019 分析报告 / Magniber2 报告 | 2019 | B | https://seed.kisa.or.kr/async/MultiFile/download.do?FS_KEYNO=FS_0000000300&MNK=MN_0000001279 ；https://seed.kisa.or.kr/async/MultiFile/download.do?FS_KEYNO=FS_0000000239&MNK=MN_0000001279 ；https://seed.kisa.or.kr/kisa/Board/76/detailView.do |
| AhnLab ASEC, Magniber 解密工具说明 | 2018-04-11 | B | https://asec.ahnlab.com/en/17160/ |
| BleepingComputer, "Magniber 2022-2024 Ransomware Support Topic" | 2022-04→2026 | B | https://www.bleepingcomputer.com/forums/t/771427/magniber-2022-2024-ransomware-random-5-9-char-ext-support-topic/ |
