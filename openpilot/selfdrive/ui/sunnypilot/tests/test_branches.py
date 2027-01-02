"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
import pytest

from openpilot.selfdrive.ui.sunnypilot.branches import is_prebuilt_branch

# a fork that publishes prebuilts under tier names, as AdventurePilot does since 2026-11-29
REMOTE = ["dev", "dev-src", "dev-a", "dev-a-src", "stg-a", "stg-a-src", "rel2026", "rel2026-src", "devj",
          "upcoming/dev", "upcoming/dev-pre", "release-tizi", "staging", "master", "old-prebuilt", "instructions"]


@pytest.mark.parametrize("branch", ["dev", "dev-a", "stg-a", "rel2026", "upcoming/dev-pre", "old-prebuilt"])
def test_prebuilt(branch):
  assert is_prebuilt_branch(branch, REMOTE)


@pytest.mark.parametrize("branch", ["dev-src", "dev-a-src", "devj", "upcoming/dev", "staging", "master", "instructions"])
def test_not_prebuilt(branch):
  assert not is_prebuilt_branch(branch, REMOTE)


def test_tier_name_without_its_source_branch_is_not_assumed_prebuilt():
  assert not is_prebuilt_branch("dev-a", ["dev-a", "master"])
