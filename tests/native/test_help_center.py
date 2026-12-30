"""The Help menu is available before opening data and follows the UI locale."""

import os
from pathlib import Path
import subprocess

import pytest


ROOT = Path(__file__).resolve().parents[2]


def test_help_center_guide_and_about():
    override = os.environ.get("BF_TEST_NATIVE_APP")
    candidates = [
        ROOT / "native/build/bf_app",
        ROOT / "native/build/bf_app.exe",
        ROOT / "native/build-windows/Release/bf_app.exe",
    ]
    app = Path(override) if override else next((path for path in candidates if path.exists()), None)
    if app is None:
        pytest.skip("Build bf_app first")

    result = subprocess.run(
        [str(app), "--smoke-ui-help-center"],
        cwd=ROOT,
        env=dict(os.environ, QT_QPA_PLATFORM="offscreen"),
        capture_output=True,
        encoding="utf-8",
        errors="replace",
        timeout=60,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "smoke-ui-help-center-ok locales=5 topics=9 version=true contact=true order=true" in result.stdout
