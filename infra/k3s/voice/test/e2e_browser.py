#!/usr/bin/env python3
"""End to end test of the voice assistant: a headless Chromium opens the page, a WAV file plays as its microphone,
and what the page hears, says and measures is printed with the time since Start.

    python e2e_browser.py http://localhost:38700 microphone.wav --seconds 40

Needs the Python package playwright and its Chromium, and running services (../local.sh up). run_e2e.sh makes the
microphone files with the voice service and runs this in a container.
"""

import argparse
import json
import sys
import time

from playwright.sync_api import sync_playwright


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("url")
    parser.add_argument("microphone")
    parser.add_argument("--seconds", type=float, default=40)
    parser.add_argument("--voice", default="")
    args = parser.parse_args()

    events = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(args=[
            "--use-fake-device-for-media-stream",
            "--use-fake-ui-for-media-stream",
            f"--use-file-for-fake-audio-capture={args.microphone}%noloop",
            "--autoplay-policy=no-user-gesture-required",
        ])
        page = browser.new_context(permissions=["microphone"]).new_page()
        start = time.monotonic()

        def note(line):
            events.append(line)
            print(f"{time.monotonic() - start:7.2f}  {line}", flush=True)

        page.on("console", lambda message: note(message.text))
        page.on("pageerror", lambda error: note(f"PAGEERROR {error}"))
        page.goto(args.url)
        start = time.monotonic()
        page.click("#start")
        # selectors, not a script to evaluate: the content security policy of the page stays in force
        page.wait_for_selector("body:not([data-state=loading]):not([data-state=stopped])", timeout=60000)
        note("READY")
        if args.voice:
            page.select_option("#voice", label=args.voice)
        page.wait_for_timeout(int(args.seconds * 1000))
        print("--- transcript")
        for line in page.locator("#log p").all():
            print(f"{line.get_attribute('class')}: {line.inner_text()}")
        browser.close()

    metrics = [json.loads(e[8:]) for e in events if e.startswith("METRICS ")]
    heard = [e for e in events if e.startswith("HEARD ")]
    failed = [e for e in events if e.startswith("PAGEERROR")]
    if failed or not heard or not any("firstAudioMs" in m for m in metrics):
        print("FAIL")
        return 1
    print("PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
