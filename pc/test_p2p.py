#!/usr/bin/env python3
"""P2P地震情報 JSON API v2 の接続テスト。

追加ライブラリ不要。Python 3.9 以降を想定。
実行: python pc/test_p2p.py
"""

import json
import sys
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import Request, urlopen


API_URL = "https://api.p2pquake.net/v2/history"
PARAMS = {
    "codes": 551,  # 551: 気象庁の地震情報
    "limit": 10,
    "offset": 0,
}
TIMEOUT_SECONDS = 15


def main() -> int:
    url = f"{API_URL}?{urlencode(PARAMS)}"
    request = Request(
        url,
        headers={"User-Agent": "cardputeradv-earthquake-monitor/pc-test"},
        method="GET",
    )

    print("P2P地震情報 API v2 接続テスト")
    print(f"Request: {url}")

    try:
        with urlopen(request, timeout=TIMEOUT_SECONDS) as response:
            status = response.status
            body = response.read().decode("utf-8")

        print(f"HTTP Status: {status}")

        data = json.loads(body)
        if not isinstance(data, list):
            print("Unexpected response: JSONのトップレベルが配列ではありません。")
            print(json.dumps(data, ensure_ascii=False, indent=2))
            return 1

        print(f"取得件数: {len(data)}")
        print("\n--- Response JSON ---")
        print(json.dumps(data, ensure_ascii=False, indent=2))

        print("\n--- Result ---")
        print("接続成功: APIからJSONを取得できました。")
        return 0

    except HTTPError as exc:
        print(f"HTTP Error: {exc.code} {exc.reason}", file=sys.stderr)
        try:
            detail = exc.read().decode("utf-8", errors="replace")
            if detail:
                print(detail, file=sys.stderr)
        except OSError:
            pass
        return 1
    except URLError as exc:
        print(f"通信エラー: {exc.reason}", file=sys.stderr)
        return 1
    except TimeoutError:
        print("タイムアウト: APIから時間内に応答がありませんでした。", file=sys.stderr)
        return 1
    except json.JSONDecodeError as exc:
        print(f"JSON解析エラー: {exc}", file=sys.stderr)
        return 1
    except OSError as exc:
        print(f"実行時エラー: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
