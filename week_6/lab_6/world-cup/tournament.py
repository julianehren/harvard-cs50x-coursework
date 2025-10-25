# Done on April 18, 2023

import csv
import sys
import random

# Number of simluations to run
N = 1000


def main():

    # Ensure correct usage
    if len(sys.argv) != 2:
        sys.exit("Usage: python tournament.py FILENAME")

    teams = []

    # TODO
    # Read the team data from the CSV file into our program’s memory
    with open(sys.argv[1]) as file:
        # With "reader", we now have an object we can loop over, reading the file one row at a time, treating each row as a dictionary
        reader = csv.DictReader(file)
        for line in reader:
            # It seems like the DictReader automatically notices, that the first line of the file are the "keys", as they do not show up in "teams" later
            # By default, all values read from the file will be strings, so be sure to first convert the team’s rating to an int
            # Wrong: team_dict = {"team": line["team"], "rating": int(line["rating"])}
            line["rating"] = int(line["rating"])
            # Add/append each team to the list "teams". Recall that each team should be a dictionary with a team name and a rating like this
            # Example format: {"team": "Uruguay", "rating": 976}
            teams.append(line)

    counts = {}

    # TODO
    # Run N tournament simulations
    for _ in range(N):
        # Use the simulate_tournament fuction to simulate each tournament and determine the winner
        # We structured simulate_tournament such that it returns the name of only one winner
        simulation_winner = simulate_tournament(teams)
        # Keep track of how many times each team wins in the counts dictionary
        # You can use the "in" keyword in Python to check if a dictionary has a particular key already.
        # For example, if "Portugal" in counts: will check to see if "Portugal" already has an existing value in the counts dictionary.
        if simulation_winner in counts:
            # Recall that if counts is a dictionary, then syntax like counts[team_name] = x will associate the key stored in team_name with the value stored in x
            # Example format: {"Uruguay": 2, "Portugal": 3}
            counts[simulation_winner] += 1
        else:
            # Putting "==" resulted in a key error here
            counts[simulation_winner] = 1

    # Print each team's chances of winning in descending order, according to counts after simulation
    for team in sorted(counts, key=lambda team: counts[team], reverse=True):
        # Print the estimated probability that each team wins the World Cup
        print(f"{team}: {counts[team] * 100 / N:.1f}% chance of winning")


def simulate_game(team1, team2):
    # Both these accepted arguments are dictionaries of a team
    """Simulate a game. Return True if team1 wins, False otherwise."""
    rating1 = team1["rating"]
    rating2 = team2["rating"]
    probability = 1 / (1 + 10 ** ((rating2 - rating1) / 600))

    # If first team wins --> True, if second team wins --> False
    return random.random() < probability


def simulate_round(teams):
    """Simulate a round. Return a list of winning teams."""
    winners = []
    # Simulate games for all pairs of teams
    for i in range(0, len(teams), 2):
        if simulate_game(teams[i], teams[i + 1]):
            winners.append(teams[i])
        else:
            winners.append(teams[i + 1])

    return winners


def simulate_tournament(teams):
    # Accepts a list of teams as an arguments. Technically, in our case this is a list of dictionaries of teams
    """Simulate a tournament (aka a games between each pair of teams). Return a list of all the teams that won the round. Return the name of winning team."""

    # TODO
    # Repeatedly simulate rounds until we’re left with one team
    # Recall that if x is a list, you can use len(x) to determine the length of the list
    # You should not assume the number of teams in the tournament, but you may assume it will be a power of 2
    while len(teams) > 1:
        # Call the simulate_round function, which simulates a single round, accepting a list of teams as input and returning a list of all of the winners
        teams = simulate_round(teams)

    # Initially, I wrote "if len(teams) == 1:" but this can also simply be omitted
    # The function should the return the name of the one remaining team
    return teams[0]["team"]


if __name__ == "__main__":
    main()