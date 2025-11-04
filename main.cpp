#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include "game.h"

using namespace std;

// Simple greedy strategy: try all 5 operations and pick the best one
char findBestMove(Game* game) {
    const char ops[] = {'A', 'B', 'C', 'D', 'E'};
    int bestReward = -1;
    char bestOp = 'C';
    int bestHits = -1;

    // Try each operation
    for (char op : ops) {
        Game::Save* save = game->save();
        int reward = game->play(op);
        int hits = game->bricksHit();

        // Prefer operations that hit more bricks, with reward as tiebreaker
        if (hits > bestHits || (hits == bestHits && reward > bestReward)) {
            bestHits = hits;
            bestReward = reward;
            bestOp = op;
        }

        game->load(save);
        game->erase(save);
    }

    return bestOp;
}

int main() {
    Game* game = new Game(cin);

    vector<char> operations;
    int totalBricks = game->bricksTotal();
    int maxOps = game->m;

    // Keep playing until all bricks are hit or we reach max operations
    while (game->bricksRemaining() > 0 && operations.size() < maxOps) {
        char bestOp = findBestMove(game);
        operations.push_back(bestOp);
        game->play(bestOp);
    }

    // Output the operations
    for (char op : operations) {
        cout << op << endl;
    }

    delete game;
    return 0;
}
