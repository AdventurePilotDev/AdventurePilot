"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.

Which settings are parked-only, read from the compiled settings schema (settings_ui.json), so the device can
refuse remote writes to them while driving. Derived from the schema rather than listed by hand: a new
offroad_only setting is covered as soon as the schema is recompiled.
"""
import json
import os

SETTINGS_UI_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "settings_ui.json")


def _requires(rules: list, rule_type: str) -> bool:
  """Whether these enablement rules can only pass when `rule_type` passes.

  The rule list is an implicit AND, and so is an `all` group, so a rule there is always required. Inside `any`
  it is only one way through (TorqueParamsOverride*: parked, or live torque override on), and inside `not` it is
  inverted, so neither makes the setting parked-only.
  """
  for rule in rules:
    if not isinstance(rule, dict):
      continue
    if rule.get("type") == rule_type:
      return True
    if rule.get("type") == "all" and _requires(rule.get("conditions") or [], rule_type):
      return True
  return False


def rule_params(schema: dict, rule_type: str) -> frozenset[str]:
  result: set[str] = set()

  def scan(items: list) -> None:
    for item in items:
      if not isinstance(item, dict):
        continue
      if item.get("key") and _requires(item.get("enablement") or [], rule_type):
        result.add(item["key"])
      scan(item.get("sub_items") or [])

  def scan_sections(sections: list) -> None:
    for section in sections:
      if not isinstance(section, dict):
        continue
      section_rule = _requires(section.get("enablement") or [], rule_type)
      before = set(result)
      scan(section.get("items") or [])
      for sub_panel in section.get("sub_panels") or []:
        if isinstance(sub_panel, dict):
          scan(sub_panel.get("items") or [])
      if section_rule:  # a parked-only section makes every setting in it parked-only
        keys: set[str] = set()
        _collect_keys(section, keys)
        result.update(keys - before)

  for panel in schema.get("panels") or []:
    if isinstance(panel, dict):
      scan_sections(panel.get("sections") or [])
  # brand blocks carry their items directly, with no sections layer
  for brand in (schema.get("vehicle_settings") or {}).values():
    if isinstance(brand, dict):
      scan_sections(brand.get("sections") or [])
      scan(brand.get("items") or [])

  return frozenset(result)


def _collect_keys(node, keys: set[str]) -> None:
  if isinstance(node, dict):
    if isinstance(node.get("key"), str) and "widget" in node:
      keys.add(node["key"])
    for value in node.values():
      _collect_keys(value, keys)
  elif isinstance(node, list):
    for value in node:
      _collect_keys(value, keys)


def load_offroad_only_params(path: str = SETTINGS_UI_PATH) -> frozenset[str]:
  with open(path) as f:
    return rule_params(json.load(f), "offroad_only")
