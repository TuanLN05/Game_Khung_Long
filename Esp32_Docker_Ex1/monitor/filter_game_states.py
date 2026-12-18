from platformio.device.monitor.filters.base import DeviceMonitorFilterBase


class GameStates(DeviceMonitorFilterBase):
    """Show game transitions and discard ESP32 boot ROM messages."""

    NAME = "game_states"
    states = {"Ready", "Running", "Finshed"}

    def __init__(self, options=None):
        super().__init__(options)
        self.partial = ""

    def rx(self, text):
        lines = (self.partial + text).split("\n")
        self.partial = lines.pop()
        complete = (line.rstrip("\r") for line in lines)
        return "".join(line + "\n" for line in complete if line in self.states)
