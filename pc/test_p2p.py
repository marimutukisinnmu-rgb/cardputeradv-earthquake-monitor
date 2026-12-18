#!/usr/bin/env python3
"""P2P地震情報 JSON API v2 WebSocket 接続テスト。

初回セットアップ:
    python -m pip install websockets

実行:
    python pc/test_p2p.py

Ctrl+C で終了します。
"""

import asyncio
import json
from datetime import datetime

import websockets
from websockets.exceptions import ConnectionClosed


WEBSOCKET_URL = "wss://api.p2pquake.net/v2/ws"


async def receive_messages() -> None:
    print("P2P地震情報 WebSocket 接続テスト")
    print(f"接続先: {WEBSOCKET_URL}")
    print("接続しています...")

    async with websockets.connect(
        WEBSOCKET_URL,
        open_timeout=15,
        ping_interval=20,
        ping_timeout=20,
        close_timeout=5,
        max_size=2**20,
    ) as websocket:
        print("接続成功！リアルタイム受信を待機します。")
        print("終了するには Ctrl+C を押してください。\n")

        while True:
            raw_message = await websocket.recv()
            received_at = datetime.now().astimezone().isoformat(timespec="seconds")

            try:
                message = json.loads(raw_message)
            except json.JSONDecodeError:
                print(f"[{received_at}] JSON解析できないメッセージ:")
                print(raw_message)
                continue

            print(f"\n[{received_at}] 受信")
            print(json.dumps(message, ensure_ascii=False, indent=2))

            if isinstance(message, dict):
                print(f"code: {message.get('code', '(なし)')}")
                print(f"id: {message.get('id', message.get('_id', '(なし)'))}")


async def main() -> None:
    try:
        await receive_messages()
    except ConnectionClosed as exc:
        print(f"\nWebSocket切断: code={exc.code}, reason={exc.reason}")
    except OSError as exc:
        print(f"\n通信エラー: {exc}")
    except asyncio.TimeoutError:
        print("\n接続タイムアウト")
    except KeyboardInterrupt:
        print("\nテストを終了しました。")


if __name__ == "__main__":
    asyncio.run(main())
