#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <utility>
#include <vector>

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

// You MUST NOT use any other external variables except for rows, columns and total_mines.

// Client-side game state tracking
std::vector<std::vector<char>> client_map;  // Current known map state ('?' for unknown, numbers, '@', 'X')
std::vector<std::vector<bool>> client_safe; // Cells known to be safe
std::vector<std::vector<bool>> client_mine; // Cells known to be mines
std::vector<std::vector<bool>> client_visited; // Cells that have been visited
std::vector<std::vector<bool>> client_marked;  // Cells that have been marked

/**
 * @brief The definition of function Execute(int, int, bool)
 *
 * @details This function is designed to take a step when player the client's (or player's) role, and the implementation
 * of it has been finished by TA. (I hope my comments in code would be easy to understand T_T) If you do not understand
 * the contents, please ask TA for help immediately!!!
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 * @param type The type of operation to a certain block.
 * If type == 0, we'll execute VisitBlock(row, column).
 * If type == 1, we'll execute MarkMine(row, column).
 * If type == 2, we'll execute AutoExplore(row, column).
 * You should not call this function with other type values.
 */
void Execute(int r, int c, int type);

/**
 * @brief The definition of function InitGame()
 *
 * @details This function is designed to initialize the game. It should be called at the beginning of the game, which
 * will read the scale of the game map and the first step taken by the server (see README).
 */
void InitGame() {
  // Initialize all your global variables!
  int first_row, first_column;
  std::cin >> first_row >> first_column;

  // Initialize client-side data structures
  client_map.resize(rows, std::vector<char>(columns, '?'));
  client_safe.resize(rows, std::vector<bool>(columns, false));
  client_mine.resize(rows, std::vector<bool>(columns, false));
  client_visited.resize(rows, std::vector<bool>(columns, false));
  client_marked.resize(rows, std::vector<bool>(columns, false));

  Execute(first_row, first_column, 0);
}

/**
 * @brief The definition of function ReadMap()
 *
 * @details This function is designed to read the game map from stdin when playing the client's (or player's) role.
 * Since the client (or player) can only get the limited information of the game map, so if there is a 3 * 3 map as
 * above and only the block (2, 0) has been visited, the stdin would be
 *     ???
 *     12?
 *     01?
 */
void ReadMap() {
  for (int i = 0; i < rows; i++) {
    std::string line;
    std::cin >> line;
    for (int j = 0; j < columns; j++) {
      client_map[i][j] = line[j];

      // Update visited and marked status based on current map
      if (line[j] != '?') {
        client_visited[i][j] = true;
        if (line[j] == '@') {
          client_marked[i][j] = true;
          client_mine[i][j] = true;
        } else if (line[j] == 'X') {
          client_marked[i][j] = true;
        } else if (line[j] >= '0' && line[j] <= '8') {
          client_safe[i][j] = true;
        }
      }
    }
  }
}

/**
 * @brief Count unknown neighbors around a cell
 */
int countUnknownNeighbors(int r, int c) {
  int count = 0;
  for (int di = -1; di <= 1; di++) {
    for (int dj = -1; dj <= 1; dj++) {
      if (di == 0 && dj == 0) continue;
      int ni = r + di, nj = c + dj;
      if (ni >= 0 && ni < rows && nj >= 0 && nj < columns &&
          client_map[ni][nj] == '?' && !client_marked[ni][nj]) {
        count++;
      }
    }
  }
  return count;
}

/**
 * @brief Count marked mines around a cell
 */
int countMarkedNeighbors(int r, int c) {
  int count = 0;
  for (int di = -1; di <= 1; di++) {
    for (int dj = -1; dj <= 1; dj++) {
      if (di == 0 && dj == 0) continue;
      int ni = r + di, nj = c + dj;
      if (ni >= 0 && ni < rows && nj >= 0 && nj < columns && client_marked[ni][nj]) {
        count++;
      }
    }
  }
  return count;
}

/**
 * @brief The definition of function Decide()
 *
 * @details This function is designed to decide the next step when playing the client's (or player's) role. Open up your
 * mind and make your decision here! Caution: you can only execute once in this function.
 */
void Decide() {
  // Strategy 1: Auto-explore obvious safe moves
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_visited[i][j] && client_map[i][j] >= '1' && client_map[i][j] <= '8') {
        int num = client_map[i][j] - '0';
        int marked_count = countMarkedNeighbors(i, j);
        int unknown_count = countUnknownNeighbors(i, j);

        // If number of marked mines equals the number, auto-explore remaining neighbors
        if (marked_count == num && unknown_count > 0) {
          for (int di = -1; di <= 1; di++) {
            for (int dj = -1; dj <= 1; dj++) {
              if (di == 0 && dj == 0) continue;
              int ni = i + di, nj = j + dj;
              if (ni >= 0 && ni < rows && nj >= 0 && nj < columns &&
                  client_map[ni][nj] == '?' && !client_marked[ni][nj]) {
                Execute(ni, nj, 0);  // Visit safe cell
                return;
              }
            }
          }
        }

        // If number of unknown neighbors equals the remaining mines, mark them
        if (unknown_count == num - marked_count && unknown_count > 0) {
          for (int di = -1; di <= 1; di++) {
            for (int dj = -1; dj <= 1; dj++) {
              if (di == 0 && dj == 0) continue;
              int ni = i + di, nj = j + dj;
              if (ni >= 0 && ni < rows && nj >= 0 && nj < columns &&
                  client_map[ni][nj] == '?' && !client_marked[ni][nj]) {
                Execute(ni, nj, 1);  // Mark as mine
                return;
              }
            }
          }
        }
      }
    }
  }

  // Strategy 2: Auto-explore on cells where we can
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_visited[i][j] && client_map[i][j] >= '1' && client_map[i][j] <= '8') {
        int num = client_map[i][j] - '0';
        int marked_count = countMarkedNeighbors(i, j);

        // If marked mines equal the number, auto-explore
        if (marked_count == num) {
          Execute(i, j, 2);  // Auto-explore
          return;
        }
      }
    }
  }

  // Strategy 3: Find first unknown cell and visit it (basic exploration)
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < columns; j++) {
      if (client_map[i][j] == '?' && !client_marked[i][j]) {
        Execute(i, j, 0);  // Visit unknown cell
        return;
      }
    }
  }

  // If no moves found, do nothing (shouldn't happen in a valid game)
  Execute(0, 0, 0);
}

#endif