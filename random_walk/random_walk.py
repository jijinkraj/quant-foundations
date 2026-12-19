import random

class RandomWalk:
    def __init__(self, money: float = 100.0, target: float = 1000.0, bet_size: float = 50.0, prob: float  = 0.5) -> None:
        if money is None or money <= 0:
            raise ValueError("Start position must be a real number")
        else:
            self.starting_money = money

        if target is None or target < money:
            raise ValueError("Target position must be a real number and larger than money")
        else:
            self.target = target

        if self.target == self.starting_money:
            raise ValueError("starting money and target can't be same")

        if bet_size is None or bet_size <= 0:
            raise ValueError("Best size must be finite real number")
        else:
            self.bet_size = bet_size
        if prob is None or prob < 0 or prob > 1:
            print("Prob should be between 0 and 1, resetting prob to 0.5")
            self.prob_win = 0.5
        else:
            self.prob_win = prob
        self.prob_lose = 1 - self.prob_win

    def walk(self):
        num_bets = 0
        self.money = self.starting_money
        self.history = []
        while self.money != 0 and self.money != self.target:
            out = random.choices(["win", "lose"], weights= [self.prob_win, self.prob_lose], k=1)[0]

            if out == "win":
                self.money += self.bet_size
            else:
                self.money -= self.bet_size

            self.history.append(self.money)

            num_bets += 1

        self.num_bets = num_bets

        if self.money == 0:
            print(f"lost at {self.num_bets} steps")
        else:
            print(f"won at  {self.num_bets} steps")
        
        return self.history
    
    def run_simulations(self, num_sim: int = 10):

        self.num_sim = num_sim
        num = self.num_sim
        self.sim_history = []
        for i in range(1,num+1):
            result = self.walk()
            self.sim_history.append({i : result})

        return self.sim_history

    def ruin_prob(self, n: int):

        self.run_simulations(n)
        self.sim_history
        
        ruined = 0
        for sim in self.sim_history:
            for key in sim:
                last_state = sim[key][-1]
                if last_state == 0:
                    ruined += 1
        
        ruin_prob = ruined / n

        return print(f"You will likely win {1 - ruin_prob}")

    def theoretical_ruin_prob(self):

        if self.prob_win == 0.5:
            self.theo = (self.target - self.starting_money) / self.target
        else:
            N = (self.target / self.bet_size)
            a = (self.starting_money / self.bet_size)
            ratio_p_q = (self.prob_lose / self.prob_win)

            self.theo = (ratio_p_q**N - ratio_p_q**a) / (ratio_p_q**N -1)
        
        return self.theo


