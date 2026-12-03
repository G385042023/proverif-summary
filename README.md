# proverif-summary
卒業研究で扱ったProVerifの検証ログを集計するために、C言語で作成したコマンドラインツールです。各クエリの判定を true、false、cannot be proved に分類し、補足の結果行は別に数えられるようにしました。研究で得た2件のログを使い、総行数を awk の出力と、判定の内訳をProVerifの検証ログと照合しました。
# ProVerif Log Summary

A small C command-line tool that summarises query results in ProVerif logs. I built it while learning C and tested it on logs from my undergraduate research on KEM-based security protocols.

The tool counts queries reported as `true`, `false`, or `cannot be proved`. It tracks supplementary `RESULT (even ...)` lines separately. Each count refers to an individual query, so a single protocol can contribute several results.

## Build and run

Tested on macOS with Apple Clang. The program uses POSIX `getline`.

```sh
clang -std=c17 -Wall -Wextra main.c -o summary
./summary sample.txt
```

Expected output for the included sample:

```text
Lines: 7
Result lines: 3
True lines: 1
False lines: 1
Cannot be proved lines: 1
Supplementary lines: 0
```

To analyse another log, pass its path as the argument:

```sh
./summary path/to/proverif.log
```

## Testing with research logs

The first version used `fgets` with a 256-byte buffer. It counted 1,429 lines in a log where `awk` counted 1,422. Long lines spanned multiple reads, and the program incremented the counter after each read. Switching to `getline` fixed the overcount.

I checked the revised line counts against `awk` and the query counts against ProVerif’s verification summary for two logs:
The table below reports results from two research logs. To try the tool, run ./summary sample.txt with the sample input included in this repository.

| Log | Lines | Queries | True | False | Cannot be proved | Supplementary |
|---|---:|---:|---:|---:|---:|---:|
| `protocol_002.log` | 1422 | 8 | 1 | 6 | 1 | 1 |
| `protocol_017.log` | 445 | 8 | 6 | 2 | 0 | 0 |
