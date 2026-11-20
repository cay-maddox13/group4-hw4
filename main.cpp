#include <iostream>
#include <sstream>
#include "bowling_frame.h"

using namespace std;

int current_game_total(Bowling_Frame* first_frame)
{
    int game_total = 0;

    for (Bowling_Frame* frame = first_frame; frame; frame = frame->next_frame())
    {
        game_total += frame->frame_score();
    }

    return game_total;
}

int main(int argc, char* argv[])
{
    // Expect one argument after the program name.
    if (argc != 2)
    {
        cerr << "Usage: " << argv[0] << " <number of players>\n";
        return 1;
    }

    // Read a positive whole number and reject extra characters like "2abc".
    istringstream input(argv[1]);
    int player_count;
    char extra;

    if (!(input >> player_count) || (input >> extra) || player_count < 1)
    {
        cerr << "Error: Enter a positive whole number of players.\n";
        return 1;
    }

    // Each slot stores the first frame of one player's list.
    Bowling_Frame** players = new Bowling_Frame*[player_count];

    for (int player = 0; player < player_count; ++player)
    {
        players[player] = new Bowling_Frame(1);
        Bowling_Frame* previous = players[player];

        // Link frames 2 through 10 in both directions.
        for (int number = 2; number <= 10; ++number)
        {
            Bowling_Frame* frame = new Bowling_Frame(number);
            previous->next_frame(frame);
            frame->prev_frame(previous);
            previous = frame;
        }
    }

    // Replace this message with the scoring and scoreboard code.
    cout << "Created 10 frames for each of " << player_count << " player(s).\n";

    // Save the next pointer before deleting each frame.
    for (int player = 0; player < player_count; ++player)
    {
        Bowling_Frame* frame = players[player];
        while (frame)
        {
            Bowling_Frame* next = frame->next_frame();
            delete frame;
            frame = next;
        }
    }

    delete[] players;
    return 0;
}
