# 本地数据目录说明

本目录只随仓库分发本说明文件。研究所需的真实输入与派生文件**均不提交**，由使用者按需在本地创建；`.gitignore` 已排除下文所有数据子目录和常见样本/密钥/PDF 扩展名。

```text
data/
├─ README.md
├─ samples/    # 三份 .cigoues 密文（本地只读）
├─ pdfs/       # 从出版社下载的三份官方 PDF
├─ malware/    # 可选的同月恶意样本载荷、解码派生件与 IDA 数据库
├─ ntt-keys/   # 可选的公开泄露 .der RSA 私钥（脚本可自动下载）
└─ work/       # 本地临时输出、JSON、日志（可随时删除）
```

## 1. `data/samples/`：受害者密文

放入三份 `.cigoues` 文件，**保持原文件名**：

| 文件名 | 字节数 | SHA-256 |
| --- | ---: | --- |
| `Emotional Viola Manual.pdf.cigoues` | 4,771,456 | `95a66f4885b48e00215924fbc81dd90b36205b9f16858e27a67b2fe9edf6e85a` |
| `Emotional Cello V.1.5 Manual.pdf.cigoues` | 6,149,120 | `c0dc4f616793d2c74960e38b18fc83a2223b0fe6684f7d3c2faabbeaea1a4bd8` |
| `Emotiona_Violin_Manual.pdf.cigoues` | 1,081,552 | `44803cfa28fe0d63638633f3bb93c053e424dc9624e7b2fa5d73656b6acd74f7` |

只读使用原件，不要覆盖或修改。核实哈希的方法（PowerShell）：

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath ".\data\samples\Emotional Viola Manual.pdf.cigoues"
```

> 密文本身可能就是唯一的原始证据，请先做好隔离备份并保留文件修改时间/元数据；不要上传到在线服务。

## 2. `data/pdfs/`：官方 PDF（已知原文对照）

从 Best Service 官方页面重新下载，保持原文件名：

| 文件名 | 字节数 | SHA-256 | 来源 |
| --- | ---: | --- | --- |
| `Emotional Viola Manual.pdf` | 4,771,184 | `07a766931b0b4922b9604b89dbe5c38b9c66ef45f80f49e495603336d9c7800d` | <https://ms.bestservice.com/download_files.php/10117/en> |
| `Emotional Cello V.1.5 Manual.pdf` | 6,148,858 | `707d02089cff7dee369085a1392a4656fdde63a601c95d4332b978cff42f070a` | <https://ms.bestservice.com/download_files.php/10120/en> |
| `Emotiona_Violin_Manual.pdf` | 1,081,282 | `9bd55dca4f14a0ac4aac95c49f9011103f445c1f01aadb425d389c90056fd1b0` | <https://ms.bestservice.com/download_files.php/9550/en> |

这些 PDF 受出版社版权保护，不随本仓库分发。重新下载版本与 2022-05-19 加密前原件不一定逐字节相同，仅作为长度对照和候选密钥验证 oracle。

## 3. `data/malware/`：同月样本与派生文件（可选，危险）

仅当需要复现样本静态分析时准备。**此目录中的载荷是恶意软件，绝不要执行、双击、加载或调试。**

| 文件名 | 说明 | SHA-256 |
| --- | --- | --- |
| `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358.zip` | MalwareBazaar 归档（以载荷 SHA-256 命名） | `03633702b76e24ff49b7956776c077a35cf013bfb3445faa85e44d8667139df8` |
| `magniber_payload_14dbcc8f.bin` | 从归档解压出的原 `Binaryltamwpuw3rs8k.dll`，1,197,568 字节 | `14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358` |
| `decoded_stage1.bin` | `decode_stage1.py` 生成的 45,620 字节 x64 Stage1 | `29267b7223a4d5d43405563a2463dedbd300961d3eb851bd80d27dac5f1f09ed` |
| `stage1_preblob.bin` | `decode_stage1.py` 生成的 3,621 字节未归类高熵区 | `a6a56e8266792f7ef8911308d03ed960dcce1bb122c01851175429953b318769` |

获取步骤（需要 MalwareBazaar 的 Auth-Key，仅通过环境变量注入）：

```powershell
$env:MB_API_KEY = "<从安全途径注入>"
python -B -X utf8 .\scripts\mb_query.py get 14dbcc8fc713a26f46b78ba0bc169eb4abdd6083a4bbf62357e83b989489c358 .\data\malware
# 用 7-Zip 单独解压，将载荷重命名为 magniber_payload_14dbcc8f.bin；不要运行或加载
python -B -X utf8 .\scripts\decode_stage1.py
```

IDA 数据库（`*.id0`、`*.id1`、`*.id2`、`*.nam`、`*.til`）和本机 `ntdll.dll` 副本也属于本地临时分析产物，均不应提交。

## 4. `data/ntt-keys/`：公开泄露的 `.der` 私钥（可选）

运行 `scripts/try_leaked_keys.py` 且该目录为空（或加 `--fetch`）时，脚本会从 `NTTSH-SOC/Threat_Research` 公开仓库下载 177 个 `.der` 文件到此处。

- 这些私钥对应公开资料所述 2023 年批次，不覆盖 2022-05 的三份文件；实测全部不匹配。
- 私钥只用于本地 RSA 解封测试，**不要提交到仓库或用于任何非授权用途**。
- 仓库只保留模数清单 [`evidence/ntt-keys-moduli.json`](../evidence/ntt-keys-moduli.json)。

## 5. `data/work/`：本地临时输出

用于保存 `--json`、`--out`、`--save-moduli` 等输出及临时文件；整个目录已被 `.gitignore` 排除，可随时删除。

```powershell
python -B -X utf8 .\scripts\verify_manuals.py --json .\data\work\verification.json
python -B -X utf8 .\scripts\analyze_ciphertext.py --json .\data\work\structure-analysis.json
python -B -X utf8 .\scripts\api_hash_map.py --out .\data\work\stage1_api_map.txt
```

## 6. 提交前自查

`.gitignore` 已排除以下内容，但仍建议在提交前运行 `git status --ignored` 检查：

- `.cigoues`、`.pdf`、`.der`、`.zip`、`.bin`、`.dll`、`.exe`、`.msi`
- `*.id0`、`*.id1`、`*.id2`、`*.nam`、`*.til`
- `data/samples/`、`data/pdfs/`、`data/malware/`、`data/ntt-keys/`、`data/work/`
- `__pycache__/`、`*.pyc`
