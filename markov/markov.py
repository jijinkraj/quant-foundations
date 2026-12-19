import numpy as np
import random

class MarkovChain:
    def __init__(self, states: list[str], transition_matrix: np.ndarray, current_state: str) -> None:

        self.states = states

        for i in range(transition_matrix.shape[0]):
            if not np.isclose(sum(transition_matrix[i]), 1):
                raise ValueError(f"Row {i} is not normalized")
                            
        self.transition_matrix = transition_matrix

        if current_state not in self.states:
            raise ValueError(f"{current_state} is not valid, choose one from {self.states}")

        self.current_index = self.states.index(current_state)

    def __repr__(self) -> str:
        return f"markov states: {self.states}, Transition matrix: {self.transition_matrix}"


    def step(self) -> str:
        weights = self.transition_matrix[self.current_index]
        next_state = random.choices(self.states, weights = weights, k=1)[0]
        self.current_index = self.states.index(next_state)
        return next_state

    def simulate(self, n: int) -> list[str]:
        sequence = []
        for i in range(n):
            next_state = self.step()
            sequence.append(next_state)
        self.sequence = sequence
        return sequence
    
    def n_step_probability(self, n) -> np.ndarray:
        prob_vector = np.zeros(len(self.states))
        prob_vector[self.current_index] = 1
        distribution =  prob_vector @ np.linalg.matrix_power(self.transition_matrix, n)
        return distribution
    
    def steady_state(self) -> np.ndarray:
        tm = self.transition_matrix
        e_val, e_vec = np.linalg.eig(tm.T)
        mindex = np.argmin(abs(e_val-1))
        self.the_vec = e_vec[:,mindex] / sum(e_vec[:,mindex])
        return self.the_vec



