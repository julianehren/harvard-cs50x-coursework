// Done on January 25, 2023

#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max voters and candidates
#define MAX_VOTERS 100
#define MAX_CANDIDATES 9

// preferences[i][j] is jth preference for voter i
int preferences[MAX_VOTERS][MAX_CANDIDATES];

// Candidates have name, vote count, eliminated status
typedef struct
{
    string name;
    int votes;
    bool eliminated;
}
candidate;

// Array of candidates
candidate candidates[MAX_CANDIDATES];

// Numbers of voters and candidates
int voter_count;
int candidate_count;

// Function prototypes
bool vote(int voter, int rank, string name);
void tabulate(void);
bool print_winner(void);
int find_min(void);
bool is_tie(int min);
void eliminate(int min);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: runoff [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX_CANDIDATES)
    {
        printf("Maximum number of candidates is %i\n", MAX_CANDIDATES);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
        candidates[i].eliminated = false;
    }

    voter_count = get_int("Number of voters: ");
    if (voter_count > MAX_VOTERS)
    {
        printf("Maximum number of voters is %i\n", MAX_VOTERS);
        return 3;
    }

    // Keep querying for votes
    for (int i = 0; i < voter_count; i++)
    {

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            // Record vote, unless it's invalid
            if (!vote(i, j, name))
            {
                printf("Invalid vote.\n");
                return 4;
            }
        }

        printf("\n");
    }

    // Keep holding runoffs until winner exists
    while (true)
    {
        // Calculate votes given remaining candidates
        tabulate();

        // Check if election has been won
        bool won = print_winner();
        if (won)
        {
            break;
        }

        // Eliminate last-place candidates
        int min = find_min();
        bool tie = is_tie(min);

        // If tie, everyone wins
        if (tie)
        {
            for (int i = 0; i < candidate_count; i++)
            {
                if (!candidates[i].eliminated)
                {
                    printf("%s\n", candidates[i].name);
                }
            }
            break;
        }

        // Eliminate anyone with minimum number of votes
        eliminate(min);

        // Reset vote counts back to zero
        for (int i = 0; i < candidate_count; i++)
        {
            candidates[i].votes = 0;
        }
    }
    return 0;
}

bool vote(int voter, int rank, string name)
// Current voter, currently to be indicated preference rank, name of preferred candidate
{
    // TODO
    // Record preference if vote is valid
    // Look for candidate called "name".
    // If found, update preferenecs according to rank. Return true.
    // If not found, don't update anything. Retrun false.
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i].name, name) == 0)
        {
            preferences[voter][rank] = i; // preferences[i][j] is jth preference for voter i
            return true;
        }
    }
    return false;
}

void tabulate(void)
{
    // TODO
    // Tabulate votes for non-eliminated candidates (dt.: "tabellarisch ordnen")
    // Update vote counts for each non-eliminated candidate to show how many votes they currently have.
    // Votes go to higherst preferred candidate who is not yet eliminated.
    // Count votes. If preference 1 eliminated, count preference 2. If preference 2 is eliminated, count preference 3.
    // Recall that voter_count stores the number of voters in the election and that, for each voter in our election, we want to count one ballot.
    for (int i = 0; i < voter_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            // Recall that the candidate struct has a field called eliminated, which will be true if the candidate has been eliminated from the election.
            // Recall that for a voter i, their top choice candidate is represented by preferences[i][0], their second choice candidate by preferences[i][1], etc.
            if (candidates[preferences[i][j]].eliminated == false)
            {
                // Recall that the candidate struct has a field called votes, which you’ll likely want to update for each voter’s preferred candidate.
                candidates[preferences[i][j]].votes ++;
                break;
            }
        }
    }
    return;
}

bool print_winner(void)
{
    // TODO
    // Print the winner of the election, if there is one
    for (int i = 0; i < candidate_count; i++)
    {
        // If any candidate has more than 50% of votes. Print name, return true.
        if (candidates[i].votes > voter_count * 0.5)
        {
            printf("%s\n", candidates[i].name);
            return true;
        }
    }
    // If no one has won, yet, return false.
    return false;
}

int find_min(void)
{
    // TODO
    // Return the minimum number of votes any remaining candidate has
    // We'll use later this to figure out whom to eliminate
    int min = voter_count;
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].eliminated == false && candidates[i].votes < min)
        {
            min = candidates[i].votes;
        }
    }
    return min; // Nothing changes if I leave this at 0!
}

bool is_tie(int min)
{
    // TODO
    // Return true if the election is tied between all remaining candidates, false otherwise
    // min is value from previous function
    int candidates_left = 0;
    int candidates_at_min_votes = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].eliminated == false)
        {
            candidates_left ++;

            if (candidates[i].votes == min)
            {
                candidates_at_min_votes ++;
            }
        }
    }
    if (candidates_left == candidates_at_min_votes)
    {
        return true;
    }
    return false;
}

void eliminate(int min)
{
    // TODO
    // Eliminate the candidate (or candidates) in last place (min number of votes)
    // Change elimination status from false to true
    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].eliminated == false && candidates[i].votes == min)
        {
            candidates[i].eliminated = true;
        }
    }
    return;
}