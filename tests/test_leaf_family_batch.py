"""Generators leave out members other contributors hold."""
from collections import namedtuple
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
import leaf_family_batch as batch

Member = namedtuple('Member', 'rva family')


class DropHeld(unittest.TestCase):
    def test_held_members_are_left_out(self):
        members = [Member(0x1000, 'A'), Member(0x2000, 'A'), Member(0x3000, 'B')]
        self.assertEqual(batch.drop_held(members, {0x2000, 0x9000}), [members[0], members[2]])

    def test_no_listing_keeps_every_member(self):
        members = [Member(0x1000, 'A')]
        self.assertEqual(batch.drop_held(members, None), members)
        self.assertEqual(batch.drop_held(members, set()), members)

    def test_unreadable_listing_warns_and_returns_none(self):
        with patch.object(batch.contrib, 'Ctx', side_effect=OSError('offline')):
            self.assertIsNone(batch.held_by_others())


if __name__ == '__main__':
    unittest.main()
