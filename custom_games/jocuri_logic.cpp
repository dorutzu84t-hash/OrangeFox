// --- INCEPUT COD JOCURI CUSTOM ---
static std::string xo_board[9] = {" ", " ", " ", " ", " ", " ", " ", " ", " "};
static std::string xo_turn = "X";
static bool xo_ended = false;
static int quiz_step = 0;
static int quiz_score = 0;

void handle_custom_games(const std::string& function, const std::string& arg) {
    if (function == "game_xo_reset") {
        for (int i = 0; i < 9; i++) {
            xo_board[i] = " ";
            DataManager::SetValue("xo_" + std::to_string(i), " ");
        }
        xo_turn = "X";
        xo_ended = false;
        DataManager::SetValue("xo_status", "Randul lui: X");
    }
    else if (function == "game_xo_press") {
        if (xo_ended) return;
        int idx = atoi(arg.c_str());
        if (idx >= 0 && idx < 9 && xo_board[idx] == " ") {
            xo_board[idx] = xo_turn;
            DataManager::SetValue("xo_" + std::to_string(idx), xo_turn);

            int wins[8][3] = {
                {0,1,2}, {3,4,5}, {6,7,8},
                {0,3,6}, {1,4,7}, {2,5,8},
                {0,4,8}, {2,4,6}
            };
            for (auto& w : wins) {
                if (xo_board[w[0]] != " " &&
                    xo_board[w[0]] == xo_board[w[1]] &&
                    xo_board[w[1]] == xo_board[w[2]]) {
                    DataManager::SetValue("xo_status", "A castigat: " + xo_turn + "!");
                    xo_ended = true;
                    return;
                }
            }
            xo_turn = (xo_turn == "X") ? "O" : "X";
            DataManager::SetValue("xo_status", "Randul lui: " + xo_turn);
        }
    }
    else if (function == "game_quiz_start") {
        quiz_step = 1;
        quiz_score = 0;
        DataManager::SetValue("quiz_score", "0");
        DataManager::SetValue("quiz_question", "1. Ce procesor are Galaxy A05s?");
        DataManager::SetValue("quiz_ans_1", "Snapdragon 680");
        DataManager::SetValue("quiz_ans_2", "Exynos 1280");
        DataManager::SetValue("quiz_ans_3", "Helio G99");
    }
    else if (function == "game_quiz_answer") {
        int ans = atoi(arg.c_str());
        if (quiz_step == 1) {
            if (ans == 1) quiz_score++;
            quiz_step = 2;
            DataManager::SetValue("quiz_score", std::to_string(quiz_score));
            DataManager::SetValue("quiz_question", "2. Ce este OrangeFox?");
            DataManager::SetValue("quiz_ans_1", "Un joc video");
            DataManager::SetValue("quiz_ans_2", "Un Custom Recovery");
            DataManager::SetValue("quiz_ans_3", "Un browser web");
        } else if (quiz_step == 2) {
            if (ans == 2) quiz_score++;
            quiz_step = 3;
            DataManager::SetValue("quiz_score", std::to_string(quiz_score));
            DataManager::SetValue("quiz_question", "Quiz terminat! Scor: " + std::to_string(quiz_score) + "/2");
            DataManager::SetValue("quiz_ans_1", "-");
            DataManager::SetValue("quiz_ans_2", "-");
            DataManager::SetValue("quiz_ans_3", "-");
        }
    }
}
// --- SFARSIT COD JOCURI CUSTOM ---
