#!/usr/bin/env python3
"""P2P地震情報 JSON API v2 WebSocket リアルタイム受信・JSONL記録。

初回セットアップ:
    python -m pip install websockets

実行:
    python pc/test_p2p.py

受信ログ:
    pc/logs/p2p_YYYYMMDD.jsonl
    1メッセージにつき1行。受信時刻(received_at)と受信データ(data)を保存する。

Ctrl+C で終了します。
"""

import asyncio
import json
import logging
from datetime import datetime
from pathlib import Path
from typing import Any

import websockets
from websockets.exceptions import ConnectionClosed


WEBSOCKET_URL = "wss://api.p2pquake.net/v2/ws"
LOG_DIR = Path(__file__).resolve().parent / "logs"
MAX_BACKOFF_SECONDS = 60


def append_log(message: Any, received_at: datetime) -> Path:
    """受信データを日付別JSONLファイルへ1行追記する。"""
    LOG_DIR.mkdir(parents=True, exist_ok=True)
    log_path = LOG_DIR / f"p2p_{received_at:%Y%m%d}.jsonl"

    record = {
        "received_at": received_at.isoformat(timespec="milliseconds"),
        "data": message,
    }

    # 1件ごとにflushし、Pythonのユーザー空間バッファに溜めない。
    # OS/ストレージの電源断耐性まで保証するfsyncは毎回行わない。
    with log_path.open("a", encoding="utf-8", newline="\n") as log_file:
        log_file.write(json.dumps(record, ensure_ascii=False, separators=(",", ":")))
        log_file.write("\n")
        log_file.flush()

    return log_path


async def receive_once() -> None:
    print(f"接続先: {WEBSOCKET_URL}")
    async with websockets.connect(
        WEBSOCKET_URL,
        open_timeout=15,
        ping_interval=20,
        ping_timeout=20,
        close_timeout=5,
        max_size=2**20,
    ) as websocket:
        print("接続成功！リアルタイム受信・ファイル記録を開始します。")
        print(f"保存先: {LOG_DIR}")
        print("終了するには Ctrl+C を押してください。\n")

        async for raw_message in websocket:
            received_at = datetime.now().astimezone()

            try:
                message = json.loads(raw_message)
            except (json.JSONDecodeError, UnicodeDecodeError, TypeError):
                # JSON以外のフレームも捨てず、文字列として記録する。
                if isinstance(raw_message, bytes):
                    raw_message = raw_message.decode("utf-8", errors="replace")
                message = {
                    "_raw": raw_message,
                    "_parse_error": "受信データをJSONとして解析できませんでした",
                }

            log_path = append_log(message, received_at)

            if isinstance(message, dict):
                code = message.get("code", "(なし)")
                message_id = message.get("id", message.get("_id", "(なし)"))
            else:
                code = "(JSONオブジェクトではありません)"
                message_id = "(なし)"

            print(
                f"[{received_at.isoformat(timespec='seconds')}] "
                f"受信 code={code} id={message_id}"
            )
            print(f"  保存: {log_path.name}")


async def main() -> None:
    print("P2P地震情報 WebSocket リアルタイムロガー")
    print(f"接続先: {WEBSOCKET_URL}")
    print(f"ログ保存先: {LOG_DIR}")
    backoff = 1

    while True:
        try:
            print("\nWebSocketに接続しています...")
            await receive_once()
            # 正常に終了した場合も、意図せぬ終了として再接続する。
            print("WebSocket接続が終了しました。再接続します。")
            backoff = 1
        except asyncio.CancelledError:
            raise
        except KeyboardInterrupt:
            raise
        except (ConnectionClosed, OSError, asyncio.TimeoutError) as exc:
            print(f"通信が切断されました: {exc}")
        except Exception:
            logging.exception("予期しないエラーが発生しました")

        print(f"{backoff}秒後に再接続します...")
        await asyncio.sleep(backoff)
        backoff = min(backoff * 2, MAX_BACKOFF_SECONDS)


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print("\nロガーを終了しました。")
