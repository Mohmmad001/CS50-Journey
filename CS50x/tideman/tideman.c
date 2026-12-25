#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);
bool check_cycle(int start, int loser);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {

        if (strcmp(name, candidates[i]) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            preferences[ranks[i]][ranks[j]]++;
        }
    }
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{

    int k = 0, n = 0;

    for (int i = 1; i < candidate_count; i++)
    {

        for (int j = 0; j < candidate_count - 1; j++)
        {

            if (preferences[i][j] > preferences[j][i])
            {
                pairs[k].winner = i;
                pairs[n].loser = j;
                pair_count++;
                k++;
                n++;
            }

            else if (preferences[i][j] < preferences[j][i])
            {
                pairs[k].winner = j;
                pairs[n].loser = i;
                pair_count++;
                k++;
                n++;
            }
        }
    }

    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{

    int numbers[candidate_count], g = 0;

    for (int i = 0; i < candidate_count; i++)
    {

        for (int j = 1; j < candidate_count; j++)
        {
            if (i != j)
            {
                numbers[g] = preferences[i][j] - preferences[j][i];
                if (numbers[g] > 0)
                {
                    g++;
                }

                else
                {
                    numbers[g] = (preferences[i][j] - preferences[j][i]) * -1;
                    g++;
                }
            }
        }
    }

    for (int i = 0; i < candidate_count; i++)
    {
        int max = numbers[i];
        int temp = numbers[i];
        int k = 0;

        for (int j = i + 1; j < candidate_count; j++)
        {
            if (numbers[j] > max)
            {
                max = numbers[j];
                k = j;
            }
        }
        if (k != 0)
        {
            numbers[i] = max;
            numbers[k] = temp;
        }
    }

    int n = 0;

    for (int i = 0; i < candidate_count  ; i++)
    {

        for (int j = 0; j < candidate_count; j++)
        {

            if (numbers[n] == (preferences[i][j] - preferences[j][i]))
            {
                pairs[n].winner = i;
                pairs[n].loser = j;
                n++;
                i = -1;
            }

            else if ((numbers[n]) * -1 == (preferences[i][j] - preferences[j][i]))
            {
                pairs[n].winner = j;
                pairs[n].loser = i;
                n++;
                i = -1;
            }
        }
    }

    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    int loser , found , check[candidate_count] , g = 0 , path;

      for(int i = 0; i <  candidate_count   ;i++)
      {
        loser = pairs[i].loser;
        found = 0;
        path = 0;
        g = 0;

        for(int v = 0; v < candidate_count ; v++)
        {
            check[v] = -1;
        }

        for(int j = 0;  j < candidate_count  ;j++)
        {
            if (loser == pairs[j].winner && locked[pairs[j].winner][pairs[j].loser] == true)
            {
                for (int b = 0; b < candidate_count ;b++){
                    if(check[b] == loser){
                        path++;

                    }
                }

                if(path == 0)
                {
                check[g] = loser;
                loser = pairs[j].loser;
                j = -1;
                g++;

              }
              path = 0;

            }

            if(loser == pairs[i].winner)
            {
                found = 1;
                break;
            }
        }

        if(found == 0)
        {
            locked[pairs[i].winner][pairs[i].loser] = true;
        }

        if(found == 1 && (i == candidate_count - 1 || i == candidate_count - 2 ||  i == candidate_count))
        {
            locked[pairs[i].winner][pairs[i].loser] = false;
        }

      }

    return;
}


// Print the winner of the election
void print_winner(void)
{
    bool check[candidate_count];

    for (int i = 0; i < candidate_count; i++)
    {
        check[i] = false;

        for (int j = 0; j < candidate_count; j++)
        {

            if (locked[j][i] == true)
            {
                check[i] = true;
            }

            if (j == candidate_count - 1 && check[i] == false)
            {
                printf("%s\n", candidates[i]);
            }
        }
    }

    return;
}
