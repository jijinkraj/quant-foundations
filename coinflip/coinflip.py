from typing import Optional, Union
import random

class CoinFlip:

    def __init__(self, num_flips: int, outcomes: Optional[list[str]] = None) -> None:

        self.num_flips = num_flips
        if outcomes is None:
            self.outcomes = ["Heads", "Tails"]
        else:
            self.outcomes = outcomes
        self.results: list[str] = []

    def flip(self) -> None:

        self.results = []
        for item in range(self.num_flips):
            self.results.append(random.choice(self.outcomes))

    def count(self) -> dict[str, dict[str, Union[int,float]]]:

        counts = {}
        for item in self.results:
            if item in counts:
                counts[item] += 1
            else:
                counts[item] = 1

        summary = {}
        for things in counts:
            summary[things] = {}
            summary[things]["count"] = counts[things]
            summary[things]["percent"] = (counts[things] / self.num_flips) *100
        return summary
            
