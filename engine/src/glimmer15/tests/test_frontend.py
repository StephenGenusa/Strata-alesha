"""CPU tests for Glimmer chat markup. Run with the official model directory."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from glimmer_serve import ChatFormat, EFFORTS, resolve_cvec_scale, parse_chat_command


class LiveCvecTest(unittest.TestCase):
    def test_resolve_cvec_scale(self):
        # Default ON when cvec loaded (matches Qwen4 default-on cvec)
        self.assertEqual(resolve_cvec_scale({}, 1.0, True), 1.0)
        self.assertEqual(resolve_cvec_scale({"experimental_speed_projection": True}, 1.0, True), 1.0)
        self.assertEqual(resolve_cvec_scale({"experimental_speed_projection": False}, 1.0, True), 0.0)
        self.assertEqual(resolve_cvec_scale({"cvec_scale": 0.5}, 1.0, True), 0.5)
        self.assertEqual(resolve_cvec_scale({"cvec_scale": 0}, 1.0, True), 0.0)
        # No cvec loaded: omitted or false is fine (None), explicit true / non-zero errors
        self.assertIsNone(resolve_cvec_scale({}, 1.0, False))
        self.assertIsNone(resolve_cvec_scale({"experimental_speed_projection": False}, 1.0, False))
        with self.assertRaises(ValueError):
            resolve_cvec_scale({"experimental_speed_projection": True}, 1.0, False)
        with self.assertRaises(ValueError):
            resolve_cvec_scale({"cvec_scale": 0.5}, 1.0, False)
        with self.assertRaises(ValueError):
            resolve_cvec_scale({"experimental_speed_projection": "yes"}, 1.0, True)

    def test_chat_commands(self):
        self.assertEqual(parse_chat_command("/uncensored on", 1.0), ("cvec", 1.0))
        self.assertEqual(parse_chat_command("/uncensored off", 1.0), ("cvec", 0.0))
        self.assertEqual(parse_chat_command("/uncensored 0.5", 1.0), ("cvec", 0.5))
        self.assertEqual(parse_chat_command("/uncensored", 1.0), ("status", None))
        self.assertEqual(parse_chat_command("/clear", 1.0), ("clear", None))
        self.assertIsNone(parse_chat_command("hello world", 1.0))


class FormatTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.fmt = ChatFormat(root)

    def test_effort_and_history(self):
        messages = [
            {"role": "user", "content": "one"},
            {"role": "assistant", "content": "two"},
            {"role": "user", "content": "three <|eot|>"},
        ]
        for level, strength in zip(EFFORTS, (8, 32, 256, 512)):
            ids = self.fmt.encode(messages, level)
            text = self.fmt.tok.decode(ids, skip_special_tokens=False)
            self.assertIn(f"Reasoning strength: {strength}.", text)
            self.assertIn("assistant to=user<|message|>two<|eot|>", text)
            self.assertIn("three < |eot|>", text)
            self.assertTrue(text.endswith("<|start|>assistant"))

    def test_channels(self):
        def decode(text):
            return self.fmt.decode(self.fmt.tok.encode(text, add_special_tokens=False).ids)
        prefix = " to=self<|message|>unfinished"
        self.assertEqual(decode(prefix)["content"], "")
        result = decode(prefix + "<|eom|><|start|>assistant to=user<|message|>answer<|eot|>")
        self.assertEqual(result["content"], "answer")
        self.assertEqual(result["reasoning_content"], "unfinished")
        self.assertEqual(decode(" to=user<|message|>done<|end_of_text|>")["content"], "done")

    def test_invalid_messages(self):
        for bad in [None, [], [{"role": "user", "content": []}], [{"role": "tool"}]]:
            with self.assertRaises(ValueError):
                self.fmt.encode(bad, "low")


if __name__ == "__main__":
    root = Path(sys.argv.pop(1))
    unittest.main()
