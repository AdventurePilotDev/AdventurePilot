"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections.abc import Collection

PREBUILT_SUFFIXES = ("-prebuilt", "-pre")
SOURCE_SUFFIX = "-src"


def is_prebuilt_branch(branch: str, branches: Collection[str]) -> bool:
  """Whether the branch switcher should file this branch under prebuilt branches.

  Besides the classic "<name>-prebuilt" (and "<name>-pre" CI test builds), a fork may publish its prebuilts
  under plain tier names built from a source branch: dev from dev-src, dev-a from dev-a-src, and so on. Those
  are recognised by their "<name>-src" branch being on the remote too.
  """
  return branch.endswith(PREBUILT_SUFFIXES) or f"{branch}{SOURCE_SUFFIX}" in branches
