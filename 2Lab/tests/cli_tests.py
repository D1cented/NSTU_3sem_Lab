#!/usr/bin/env python3
"""Проверки настоящего исполняемого файла и файлового режима множества."""

from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PROGRAM = ROOT / "bin" / "lr2"


def run(mode: str, data: str = "") -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [str(PROGRAM), mode], input=data, text=True, capture_output=True,
        cwd=ROOT, check=False,
    )


def expect(mode: str, data: str, output: str) -> None:
    result = run(mode, data)
    assert result.returncode == 0, (mode, result.stderr)
    assert result.stdout == output, (mode, result.stdout, output)


expect("1", "3 2\nA B C\nA B\nB C\n", "Возможно\n")
expect("3", "1 2 3 4\n3 4 5\n",
       "Объединение: {1 2 3 4 5}\nПересечение: {3 4}\nРазность A\\B: {1 2}\n")
expect("4", "sobaka\ns*ak?\n", "YES\n")
expect("5", "7 3 2 1 9 5 4 6 8 0\n", "1 4 6 8\n")
expect("6.2", "fall\nredd\n", "YES\n")
expect("7", "2 5\nSET 1 10\nSET 2 20\nGET 1\nSET 3 30\nGET 2\n", "10 -1\n")

with tempfile.TemporaryDirectory() as directory:
    data_file = Path(directory) / "set.txt"
    commands = [
        ('SETADD "two words"', "OK\n"),
        ("SETADD cat", "OK\n"),
        ('SET_AT "two words"', "TRUE\n"),
        ("SETDEL cat", "OK\n"),
        ("SET_AT cat", "FALSE\n"),
    ]
    for query, expected in commands:
        result = subprocess.run(
            [str(PROGRAM), "2", "--file", str(data_file), "--query", query],
            text=True, capture_output=True, cwd=ROOT, check=False,
        )
        assert result.returncode == 0, result.stderr
        assert result.stdout == expected, (query, result.stdout)

benchmark = run("6")
assert benchmark.returncode == 0, benchmark.stderr
lines = benchmark.stdout.strip().splitlines()
assert len(lines) == 20, len(lines)  # заголовок, столбцы и 18 измерений
assert "linear" in benchmark.stdout and "double" in benchmark.stdout

print("CLI и файловый режим: все проверки пройдены")
