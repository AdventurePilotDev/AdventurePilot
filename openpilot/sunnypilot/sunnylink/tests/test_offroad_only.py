"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from openpilot.sunnypilot.sunnylink.offroad_only import rule_params

OFFROAD = {"type": "offroad_only"}
LONG = {"type": "capability", "field": "has_longitudinal_control", "equals": True}


def _schema(items, section_enablement=None, vehicle_items=None):
  section = {"id": "s", "items": items}
  if section_enablement is not None:
    section["enablement"] = section_enablement
  return {"panels": [{"id": "p", "sections": [section]}],
          "vehicle_settings": {"rivian": {"items": vehicle_items or []}}}


def _item(key, enablement):
  return {"key": key, "widget": "toggle", "enablement": enablement}


def test_top_level_rule():
  assert rule_params(_schema([_item("A", [OFFROAD, LONG]), _item("B", [LONG])]), "offroad_only") == {"A"}


def test_inside_all_counts():
  assert rule_params(_schema([_item("A", [{"type": "all", "conditions": [LONG, OFFROAD]}])]), "offroad_only") == {"A"}


def test_inside_any_or_not_does_not():
  items = [_item("A", [{"type": "any", "conditions": [{"type": "param", "key": "X", "equals": True}, OFFROAD]}]),
           _item("B", [{"type": "not", "condition": OFFROAD}])]
  assert rule_params(_schema(items), "offroad_only") == frozenset()


def test_sub_panels_sub_items_and_vehicle_items():
  section_items = [{"key": "A", "widget": "toggle", "enablement": [LONG], "sub_items": [_item("C", [OFFROAD])]}]
  schema = _schema(section_items, vehicle_items=[_item("V", [OFFROAD])])
  schema["panels"][0]["sections"][0]["sub_panels"] = [{"id": "sp", "items": [_item("S", [OFFROAD])]}]
  assert rule_params(schema, "offroad_only") == {"C", "S", "V"}


def test_parked_only_section_covers_its_items():
  assert rule_params(_schema([_item("A", []), _item("B", [LONG])], section_enablement=[OFFROAD]), "offroad_only") == {"A", "B"}
