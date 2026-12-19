# 2022 年 5 月 19 日的 `.cigoues` 文件能恢复吗？

> 返回 [项目首页](../README.md) · 完整静态分析与复现记录见 [`static-analysis.md`](static-analysis.md) · 公开资料调研见 [`public-research.md`](public-research.md)。

**结论：在不知道攻击者 RSA 私钥或原始每文件 key/IV 的情况下，这三份 `.cigoues` 文件目前没有可行的解密办法。** 它们对应的三本 Kontakt 手册可以从 Best Service 重新下载并正常阅读；截至 2026 年 12 月 19 日，本次没有解出密文，也没有找到明确支持这一批文件的公开解密工具。对同月样本的静态分析（详见 [`static-analysis.md`](static-analysis.md)）同样没有给出可行的密钥恢复办法。

> 本仓库不包含受害者密文、官方 PDF、恶意样本或解密输出。下表只给出出版社官方下载链接与本仓库记录的核对数据；复核方法见[本地复核](#本地复核)。

## 可重新下载的官方手册

| 官方 PDF | 版本与页数 | 官方副本字节数 | 对应密文字节数 | 增加字节数 | 下载来源 |
| --- | --- | ---: | ---: | ---: | --- |
| Emotional Viola Manual | 1.0.0 · 18 页 | 4,771,184 | 4,771,456 | 272 | [产品页](https://www.bestservice.com/fr/emotional_viola.html) · [PDF](https://ms.bestservice.com/download_files.php/10117/en) |
| Emotional Cello V.1.5 Manual | 1.5.0 · 19 页 | 6,148,858 | 6,149,120 | 262 | [产品页](https://www.bestservice.com/fr/emotional_cello.html) · [PDF](https://ms.bestservice.com/download_files.php/10120/en) |
| Emotiona_Violin_Manual | 1.0.0 · 18 页 | 1,081,282 | 1,081,552 | 270 | [产品页](https://www.bestservice.com/fr/emotional_violin.html) · [PDF](https://ms.bestservice.com/download_files.php/9550/en) |

三份下载文件的名称与各自去掉 `.cigoues` 后的文件名完全一致，包括小提琴文件名中少写的字母。PDF 的内部日期均早于事发时间，它们很可能与当年的手册同版。没有加密前的哈希，无法确认当年保存的文件是否逐字节相同，个人批注也无法靠重新下载找回。

## 样本说明了什么

- **时间吻合。** 三份密文的最后修改时间都在北京时间 2022 年 5 月 19 日 11 时 54 分 11 秒内，最早与最晚相差约 36 毫秒。结合对勒索信的记忆和[火绒对当年传播时间的记录](https://www.huorong.cn/document/tech/vir_report/857)，很可能属于同一次 Magniber 事件。没有看到勒索信原件，无法确定具体变种。
- **长度吻合。** 如果先填充到下一个 16 字节边界，再附加 256 字节，那么三份文件预计分别增加 16 + 256、6 + 256、14 + 256 字节，实测全部吻合。[Malwarebytes](https://www.malwarebytes.com/blog/news/2018/07/magniber-ransomware-improves-expands-within-asia) 记录过这种尾部结构。[火绒](https://www.huorong.cn/document/tech/vir_report/857) 和 [Trend Micro](https://www.trendmicro.com/vinfo/gb/security/news/ransomware-spotlight/ransomware-spotlight-magniber) 也记录过用 AES 加密文件、用 RSA 保护文件密钥的做法。长度只能检验这种解释是否合理，无法单独认定算法。
- **没有发现可直接拼回的内容。** 密文全文件中均未检出 `%PDF-`、`startxref`、`%%EOF`、`endstream`。逐一对照官方副本，在任意偏移都没有找到连续相同的 16 字节。两种不同的扫描方法得到了相同结果。这使得只改后缀、替换文件头、裁掉尾部就能复原的可能性很低。这个结论仅针对这三份 PDF。

## 有了公开原文，能解开别的文件吗？

**目前没有可靠方法从这三对文件得到其他文件的密钥。** [已知 Magniber 变种会给各文件分别生成密钥](https://www.malwarebytes.com/blog/news/2018/07/magniber-ransomware-improves-expands-within-asia)。因此，即使这三份 PDF 与旧版逐字节相同，也不能把相同后缀当成使用同一把密钥的证据。保留它们的价值在于，未来若有可信恢复工具，可以先在副本上核对结果。

研究人员曾对特定的 [Magniber v2 样本](https://www.mdpi.com/2079-9292/10/1/16) 做过成功的恢复实验。论文早于本次事件，无法据此确认 2022 年 5 月的这一批也适用。查阅 [No More Ransom](https://www.nomoreransom.org/en/decryption-tools.html) 及 [KISA 恢复目录](https://seed.kisa.or.kr/kisa/adverse/SearchRansomware.do?pageIndex=16)，未找到声明支持 `.cigoues` 或这波感染的工具。

## 公开工具的适用范围

| 感染线索 | 适用条件与官方说明 |
| --- | --- |
| 原始加密后缀为 `.kgpvwnr`，约 2017 年 10 月出现 | [KISA 工具页](https://seed.kisa.or.kr/kisa/Board/56/detailView.do) 和 No More Ransom 收录的是同一款工具。[手册第 2 至 4 页](https://www.nomoreransom.org/uploads/Magniber_decryption_tool_user_manual.pdf#page=2) 明确仅支持这个变种。其他文件改名无效。 |
| 2018 年春季部分旧变种 | [AhnLab 工具](https://www.ahnlab.com/ko/support/download/vacc/121) 需要数据库有与后缀匹配的密钥。若只有密钥、缺少初始向量（IV），还需同一文件的原版与加密版。仅有文件对不足以恢复未收录的变种。[厂商说明](https://asec.ahnlab.com/en/17160/) 注明数据库已于 2019 年 10 月停更，工具仅限非商业用途。 |
| 2018 年 6 月起出现的改版 | [AhnLab](https://asec.ahnlab.com/ko/1274/) 确认当时出现的改版已超出旧工具的能力。[Bitdefender 在 2022 年](https://www.bitdefender.com/en-us/blog/hotforsecurity/magniber-ransomware-making-rounds-on-warez-sites-posing-as-windows-10-updates) 和 [Avast 在 2024 年第三季度](https://blog.avast.com/threat-report-q3-2024) 也分别指出，当时流行的版本暂无可用解密器。日期仅供初筛。 |

[AhnLab 的公开后缀表](https://asec.ahnlab.com/ko/1125/) 中可读的 305 行扩展名里没有 `.cigoues`。厂商旧文中的两份 Excel 附件本次均返回 HTTP 404，因此这里仅指网页列出的记录。[KISA 2024 年 8 月 26 日的 Magniber 公告](https://seed.kisa.or.kr/kisa/Board/180/detailView.do) 列出的是分析报告，未附新版解密器。

## 如果另有无法重新下载的文件

优先查 2022 年 5 月 19 日之前的离线备份、旧电脑、分享给他人的附件和项目自动保存目录。对音乐工程，单独导出的音轨、MIDI、试听混音也可能保留创作内容。若找到勒索信，保留原件和文件时间，不访问其中的链接。后续可按 [KrCERT 官方指南](https://www.krcert.or.kr/kr/bbs/view.do?bbsId=B0000030&menuNo=205027&nttId=70080) 咨询具体变种的支持情况。

## 补充：同月样本的静态分析（未运行样本）

为判断能否从加密时间、文件名或已知原文倒推密钥，2026 年 12 月 19 日对一枚同一时期的 Magniber 样本做了纯静态分析。样本来自 MalwareBazaar，SHA-256 `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358`（2022-05-11，原文件名 `Binaryltamwpuw3rs8k.dll`，1,197,568 字节，MSI 自定义动作载荷）。它的硬编码加密后缀是 `gdecwhw`、互斥体是 `\BaseNamedObjects\b5x8202hy1`，**并不是** `.cigoues`。所以它只能说明“2022 年 5 月的 Magniber 如何加密”，不能证明该机器上的样本与它逐字节相同。样本从未被执行；只在干净的 Python 进程里调用过本机微软 `ntdll.dll` 的 `RtlRandomEx` 作对照。

### 样本的加密流程

- 外层 DLL 导出函数用链式 XOR（`out[i] = src[i] ^ out[i-1] ^ 0xC2`）解出 45,620 字节的 x64 核心；核心还能拼出 GadgetToJScript 的 `.sct` / HTML+JScript 载荷（`regsvr32.exe scrobj.dll /s /u /n /i:...\Users\Public\r3466gu4g4`、`fodhelper.exe`、`compmgmtlauncher.exe`）。这些属于初始访问/提权部分，与文件密钥无关。
- 核心解析的 10 个 API 哈希全部与本机 System32 导出表唯一对上：`kernel32!LoadLibraryW`、`ntdll!RtlRandomEx`、`kernel32!GetTickCount`、`advapi32!CryptAcquireContextW`、`advapi32!CryptImportKey`、`advapi32!CryptSetKeyParam`、`advapi32!CryptEncrypt`、`advapi32!CryptDestroyKey`、`advapi32!CryptReleaseContext`、`kernel32!WinExec`（映射见 [`evidence/ida/stage1_api_map.txt`](../evidence/ida/stage1_api_map.txt)）。
- **每个文件各自生成一把密钥和一个 IV。** 字节生成函数 `sub_100015B0`（调用处传入 `ecx=250` 作模数、`edx=10` 作累加次数）的步骤：
  1. 每次累加都从 `KUSER_SHARED_DATA + 0x320` 读取 `TickCount.LowPart` 作为种子；若为 0 则退回 `GetTickCount()`。
  2. 以该种子调用 `RtlRandomEx`，把**返回值**写入种子，再调用一次 `RtlRandomEx`。
  3. 取第二次调用返回值 `% 255` 累加；10 次后返回 `sum % 250`，调用方再加 3。因此密钥/IV 的每个字节只落在 `0x03`–`0xFC`。
  4. 密钥 16 字节、IV 16 字节，各跑 16 次上述过程。
- 加密使用 CryptoAPI：`CryptImportKey` 导入 AES-128 的 `PLAINTEXTKEYBLOB`（`0x208` / `CALG_AES_128 = 0x660E` / 16 字节密钥）；`CryptSetKeyParam(hKey, KP_MODE=4, CRYPT_MODE_CBC=1)`；`CryptSetKeyParam(hKey, KP_IV=1, iv)`；随后以 1 MiB 分块 `CryptEncrypt` 写回（PKCS#7 填充）。
- 文件末尾的 256 字节：样本内置一枚 RSA-2048 `PUBLICKEYBLOB`（`e=65537`，模数 `c6cf1b23…92aef`，完整值见 [`evidence/stage1_rsa_pubkey.json`](../evidence/stage1_rsa_pubkey.json)），用 `CryptImportKey` 导入后，对 `key ‖ IV` 共 32 字节做 `CryptEncrypt`，输出 256 字节追加在密文末尾。

这与之前对三份 `.cigoues` 密文的测量一致：加密后的正文是 16 的倍数；额外字节 272 / 262 / 270 = PKCS#7 填充（16 / 6 / 14）+ 256 字节；密文高熵，没有 ECB 块碰撞或流复用。

### 为什么不能按加密时间枚举密钥

单看上面的步骤，种子只来自每 15.625 ms 递增一次的 `TickCount`（实测约 64.8 次/秒）。如果 `RtlRandomEx` 像 `RtlUniform` 那样是纯函数（`seed' = (2147483629*seed + 2147483587) mod 0x7FFFFFFF`），在文件修改时间附近枚举有限个 tick 值就能重算 key/IV，并用已知原文核对。**但本样本解析并调用的是 `RtlRandomEx`，不是 `RtlUniform`。**

从本机 Windows 10 19045（build `0x4A65`）的 `ntdll.dll` 静态反编译得到 `RtlRandomEx` 的真实逻辑（存于 [`evidence/ida/ntdll_rtlrandom.c`](../evidence/ida/ntdll_rtlrandom.c)）：

```c
v2 = RtlpRandomExAuxVarY & 0x7F;
v3 = (2147483629 * *Seed + 2147483587) % 0x7FFFFFFF;
*Seed = v3;                                             // LCG 只决定写回的种子
v4 = xchg(&RtlpRandomExConstantVector[v2], v3);         // 128 项全局状态表
v5 = (*(BYTE*)0x7FFE0290 != 0) ? rdrand32() : 0;        // RDRAND 支持标志
result = v5 ^ v4;
InterlockedExchangeAdd(&RtlpRandomExAuxVarY, result);
return result;                                          // 返回值 ≠ *Seed
```

- 这张 128 项状态表和 `AuxVarY` 在进程内首次使用时由 `RtlpInitRandomExVector` 初始化：取 `NtQueryInformationProcess` 的 ProcessCookie 与 ntdll 的 `/GS` 安全 Cookie 异或，再用 LCG 填表并置 `AuxVarY`（反编译存于 [`evidence/ida/ntdll_random_init.c`](../evidence/ida/ntdll_random_init.c)）。此后每次调用都会改写表项和 `AuxVarY`，并且该表还与堆随机数等其它调用者共享。
- 在本机 `KUSER_SHARED_DATA + 0x290`（`PF_RDRAND_INSTRUCTION_AVAILABLE`）实测为 1，因此每次返回值还会异或一条硬件 `RDRAND` 随机数。
- 在样本的循环里，第一次 `RtlRandomEx` 的**返回值**被直接拿去当第二次调用的种子，所以第二次调用早已不只依赖 tick，而依赖硬件随机数和全局表状态；被取作字节的正是第二次调用的返回值。
- 实测（[`evidence/probes/fresh-process.txt`](../evidence/probes/fresh-process.txt)）：三个全新进程用同一个种子 `0x12345678` 调 `RtlRandomEx`，调用后的 `*Seed` 都是 `0x3851eb51`，返回值却分别是 `0x3a1093a6`、`0xc9e9ff13`、`0xc310337f`。同一进程内对固定种子连续调用 10 次，结果也全不相同（[`evidence/probes/rtlrandom.txt`](../evidence/probes/rtlrandom.txt)）。作为对照，`RtlUniform` 对固定种子每次都返回同一个值。

所以，即使知道文件修改时间、知道 15.625 ms 的 tick 粒度，也缺少 `RtlpRandomExConstantVector`、`AuxVarY` 以及每条 `RDRAND` 输出，无法从时间重算 key/IV。样本主流程在 `0x00A58` 等处也调用过同一个 PRNG 生成器 `sub_100015B0`，进程内状态只会更早被推进。即便在没有 `RDRAND` 的旧 CPU 上，返回值仍取决于进程内不可知的全局表与初始 Cookie，结论不变；“纯 LCG 可枚举”的 `RtlUniform` 分支并未被这个样本使用。

### 其它恢复路径核对

- **RSA 私钥**：三份密文末尾的 256 字节是 RSA-2048 密文。没有对应私钥，就不能解出其中的 `key ‖ IV`。已知原文只能验证某个候选密钥是否正确（首块和末尾填充块），不能推出候选。
- **公开泄露密钥**：对 177 把公开的 NTT 相关私钥逐把做了模数匹配与解密尝试，三份 trailer 全部没有结构命中（脚本 [`scripts/try_leaked_keys.py`](../scripts/try_leaked_keys.py)，模数记录见 [`evidence/ntt-keys-moduli.json`](../evidence/ntt-keys-moduli.json)）；本样本内置的模数也不在该集合中。
- **已知原文**：三份官方 PDF 只能作为验证用的 oracle。每份文件各自独立生成 key/IV，已知一对文件的原文和密文既不能解出另一份，也不能从 AES-128 的 `2^128` 密钥空间里搜出 key。
- **公开解密工具**：截至 2026-12-19 仍未找到声明支持 `.cigoues` 或这一批 2022-05 样本的可用解密器。

### 对三份 `.cigoues` 文件的结论

对 `.cigoues` 这三份文件，现有证据支持的结论是：**没有可行的办法在不知道攻击者 RSA 私钥或原始 key/IV 的情况下解密。** 静态分析给出的算法（每文件独立 AES-128-CBC + PKCS#7、末尾 RSA-2048 包裹 `key ‖ IV`、key/IV 由 `RtlRandomEx` 生成）与密文观测一致；而 key/IV 由带硬件随机数和进程全局状态的 `RtlRandomEx` 生成，时间枚举这条原本可能绕过 RSA 的思路也不成立。保留原件和离线备份仍是目前唯一现实的恢复途径。

**边界说明**：上述密钥生成细节来自 2022-05-11 的 `gdecwhw` / `b5x8202hy1` 样本；受害者对应的 `.cigoues` 样本未取得。如果不同构建在密钥生成上改过实现，结论的适用范围会相应受限；但目前没有公开证据表明存在更弱的构建，也没有可用解密器。

## 本地复核

原始文件未随仓库分发。要让脚本复核，需要自行准备：

1. 三份 `.cigoues` 密文，按原文件名放入 `data/samples/`。
2. 从上方 Best Service 链接下载的三份官方 PDF，按原名放入 `data/pdfs/`。
3. 如需重跑泄露私钥测试，可让脚本自动下载公开的 `.der` 到 `data/ntt-keys/`，或将已有私钥目录传给 `--keys`。

各目录的完整说明见 [`data/README.md`](../data/README.md)。核验记录见 [`evidence/verification.json`](../evidence/verification.json)，其中包含六份文件的哈希和字节数、三份密文的修改时间及逐对检测结果；密文结构统计见 [`evidence/structure-analysis.json`](../evidence/structure-analysis.json)。本次没有向在线服务提交样本，也没有运行解密程序。

在仓库根目录运行下面的命令可复核结果（只需 Python 标准库；`--json` 将结果写到本地 `data/work/`，该目录不提交）：

```powershell
python -B -X utf8 .\scripts\verify_manuals.py --json .\data\work\verification.json
python -B -X utf8 .\scripts\analyze_ciphertext.py --json .\data\work\structure-analysis.json
python -B -X utf8 .\scripts\try_leaked_keys.py --save-moduli .\data\work\ntt-keys-moduli.json
```

更完整的逆向证据、脚本说明与局限性见 [`static-analysis.md`](static-analysis.md)。
