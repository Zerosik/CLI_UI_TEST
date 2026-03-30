#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <conio.h>
#include <windows.h>
#include "Player.h"
#include "SceneImageData.cpp"

//struct Player
//{
//    std::string name = "Hero";
//    int hp = 100;
//    int maxHp = 100;
//    int coin = 30;
//};

struct SceneData
{
    std::vector<std::string> sceneImage;
    std::string description;
    std::vector<std::string> options;
    int selectedIndex = 0;
};

struct GameState
{
    Player player;
    SceneData scene;
};

enum class Color
{
    Default,
    Red,
    Green,
    Yellow,
    Cyan,
    White
};

struct Cell
{
    char ch = ' ';
    Color fg = Color::Default;
};

class ConsoleRenderer
{
public:
    ConsoleRenderer(int width, int height)
        : width(width), height(height),
        buffer(height, std::string(width, ' '))
    {
    }

    void render(const Player& player, const SceneData& scene)
    {
        clear();
        drawScenePanel(0, 0, 70, 20);
        drawStatusPanel(70, 0, 30, 16, player);
        drawDescriptionPanel(0, 20, 70, 8, scene.description);
        drawChoicePanel(70, 16, 30, 12, scene.options, scene.selectedIndex);
        present();
    }

private:
    int width;
    int height;
    std::vector<std::string> buffer;

private:
    void clear(char fill = ' ')
    {
        for (auto& row : buffer)
        {
            row.assign(width, fill);
        }
    }

    void present() const
    {
        std::cout << "\x1b[2J";
        std::cout << "\x1b[H";

        for (const auto& row : buffer)
        {
            std::cout << row << '\n';
        }
    }

    void putChar(int x, int y, char ch)
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            buffer[y][x] = ch;
        }
    }

    void drawText(int x, int y, const std::string& text)
    {
        if (y < 0 || y >= height) return;

        for (int i = 0; i < static_cast<int>(text.size()); ++i)
        {
            int px = x + i;
            if (px >= 0 && px < width)
            {
                buffer[y][px] = text[i];
            }
        }
    }

    void drawHorizontalLine(int x, int y, int length, char ch = '-')
    {
        if (y < 0 || y >= height) return;

        for (int i = 0; i < length; ++i)
        {
            int px = x + i;
            if (px >= 0 && px < width)
            {
                buffer[y][px] = ch;
            }
        }
    }

    void drawVerticalLine(int x, int y, int length, char ch = '|')
    {
        if (x < 0 || x >= width) return;

        for (int i = 0; i < length; ++i)
        {
            int py = y + i;
            if (py >= 0 && py < height)
            {
                buffer[py][x] = ch;
            }
        }
    }

    void drawBox(int x, int y, int boxWidth, int boxHeight)
    {
        if (boxWidth < 2 || boxHeight < 2) return;

        drawHorizontalLine(x, y, boxWidth, '-');
        drawHorizontalLine(x, y + boxHeight - 1, boxWidth, '-');
        drawVerticalLine(x, y, boxHeight, '|');
        drawVerticalLine(x + boxWidth - 1, y, boxHeight, '|');

        putChar(x, y, '+');
        putChar(x + boxWidth - 1, y, '+');
        putChar(x, y + boxHeight - 1, '+');
        putChar(x + boxWidth - 1, y + boxHeight - 1, '+');
    }

    void drawParagraph(int x, int y, int maxWidth, const std::string& text)
    {
        if (maxWidth <= 0) return;

        std::vector<std::string> words = splitWords(text);

        int currentY = y;
        std::string line;

        for (const auto& word : words)
        {
            if (line.empty())
            {
                line = word;
            }
            else if (static_cast<int>(line.size() + 1 + word.size()) <= maxWidth and word != "\n")
            {
                line += ' ';
                line += word;
            }
            else
            {
                drawText(x, currentY, line);
                ++currentY;
                line = word;

                if (word == "\n") { line = ""; }
            }
        }

        if (!line.empty())
        {
            drawText(x, currentY, line);
        }
    }

    void drawMenu(int x, int y, const std::vector<std::string>& options, int selectedIndex)
    {
        for (int i = 0; i < static_cast<int>(options.size()); ++i)
        {
            std::string prefix = (i == selectedIndex) ? "> " : "  ";
            drawText(x, y + i, prefix + options[i]);
        }
    }

    std::string makeBar(int current, int maxValue, int barWidth) const
    {
        if (maxValue <= 0)
        {
            return "[" + std::string(barWidth, '.') + "]";
        }

        current = std::clamp(current, 0, maxValue);
        int filled = current * barWidth / maxValue;

        return "[" + std::string(filled, '#') + std::string(barWidth - filled, '.') + "]";
    }

    std::vector<std::string> splitWords(const std::string& text) const
    {
        std::vector<std::string> words;
        std::string current;

        for (char ch : text)
        {
            if (ch == ' ' || ch == '\t')
            {
                if (!current.empty())
                {
                    words.push_back(current);
                    current.clear();
                }
            }
            else
            {
                current += ch;
            }
        }

        if (!current.empty())
        {
            words.push_back(current);
        }

        return words;
    }

private:
    void drawScenePanel(int x, int y, int w, int h)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Scene");

        drawText(x + 30, y + 2, "#####################");
        drawText(x + 30, y + 3, "#                 # #");
        drawText(x + 30, y + 4, "#                 # #");
        drawText(x + 30, y + 5, "#                 # #");
        drawText(x + 30, y + 6, "#                 # #");
        drawText(x + 30, y + 7, "#                 # #");
        drawText(x + 30, y + 8, "#                 # #");
        drawText(x + 30, y + 9, "#                 # #");
        drawText(x + 30, y + 10, "#             @   # #");
        drawText(x + 30, y + 11, "#                 # #");
        drawText(x + 30, y + 12, "#                 # #");
        drawText(x + 30, y + 13, "#                 # #");
        drawText(x + 30, y + 14, "#                 # #");
        drawText(x + 30, y + 15, "#####################");
        drawText(x + 30, y + 16, "                     @");
        drawText(x + 30, y + 17, "                      @");
        drawText(x + 30, y + 18, "                       @");

    }
    void drawScenePanel(int x, int y, int w, int h, std::vector<std::string> sceneImage)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Scene");

        for (int i = 0; i < sceneImage.size(); i++) {
            drawText(x + 30, y + i + 2, sceneImage.at(i));
        }
    }

    void drawStatusPanel(int x, int y, int w, int h, const Player& player)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Status");
        drawText(x + 2, y + 3, "Name : " + player.name);

        drawText(x + 2, y + 4, "HP   : ");
        drawText(x + 9, y + 4, std::to_string(player.hp));
        drawText(x + 12, y + 4, "/" + std::to_string(player.maxHp));
        drawText(x + 2, y + 5, makeBar(player.hp, player.maxHp, 20));

        drawText(x + 2, y + 6, "ATK  : " + std::to_string(player.baseAttack));
        drawText(x + 2, y + 7, "SPEED: " + std::to_string(player.speed));

        drawText(x + 2, y + 8, "EXP  : ");
        drawText(x + 9, y + 8, std::to_string(player.exp));
        drawText(x + 12, y + 8, "/" + std::to_string(player.maxExp));
        drawText(x + 2, y + 9, makeBar(player.exp, player.maxExp, 20));

        drawText(x + 2, y + 10, "Gold : " + std::to_string(player.gold));
    }

    void drawDescriptionPanel(int x, int y, int w, int h, const std::string& description)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Description");
        drawParagraph(x + 2, y + 2, w - 4, description);
    }

    void drawChoicePanel(int x, int y, int w, int h,
        const std::vector<std::string>& options,
        int selectedIndex)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Choices");
        drawMenu(x + 2, y + 2, options, selectedIndex);
    }
};

class ConsoleRenderer_Color
{
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> buffer;
public:
    ConsoleRenderer_Color(int width, int height)
        : width(width), height(height),
        buffer(height, std::vector<Cell>(width))
    {
    }

    void render(const Player& player, const SceneData& scene)
    {
        clear();
        drawScenePanel(0, 0, 70, 20);
        drawStatusPanel(70, 0, 30, 16, player);
        drawDescriptionPanel(0, 20, 70, 8, scene.description);
        drawChoicePanel(70, 16, 30, 12, scene.options, scene.selectedIndex);
        present();
    }


private:
    static const char* toAnsi(Color color)
    {
        switch (color)
        {
        case Color::Red:    return "\x1b[31m";
        case Color::Green:  return "\x1b[32m";
        case Color::Yellow: return "\x1b[33m";
        case Color::Cyan:   return "\x1b[36m";
        case Color::White:  return "\x1b[37m";
        default:            return "\x1b[0m";
        }
    }
    void clear()
    {
        for (auto& row : buffer)
        {
            for (auto& cell : row)
            {
                cell.ch = ' ';
                cell.fg = Color::Default;
            }
        }
    }

    void present() const
    {
        std::cout << "\x1b[2J\x1b[H";

        for (int y = 0; y < height; ++y)
        {
            Color currentColor = Color::Default;

            for (int x = 0; x < width; ++x)
            {
                const Cell& cell = buffer[y][x];

                if (cell.fg != currentColor)
                {
                    std::cout << toAnsi(cell.fg);
                    currentColor = cell.fg;
                }

                std::cout << cell.ch;
            }

            std::cout << "\x1b[0m\n"; // 줄 끝에서 리셋
        }
    }

    void putChar(int x, int y, char ch, Color color)
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            buffer[y][x].ch = ch;
            buffer[y][x].fg = color;
        }
    }

    void drawText(int x, int y, const std::string& text, Color color = Color::Default)
    {
        if (y < 0 || y >= height) return;

        for (int i = 0; i < static_cast<int>(text.size()); ++i)
        {
            int px = x + i;
            if (px >= 0 && px < width)
            {
                buffer[y][px].ch = text[i];
                buffer[y][px].fg = color;
            }
        }
    }

    void drawHorizontalLine(int x, int y, int length, char ch = '-', Color color = Color::Default)
    {
        for (int i = 0; i < length; ++i)
        {
            int px = x + i;
            if (px >= 0 && px < width && y >= 0 && y < height)
            {
                buffer[y][px].ch = ch;
                buffer[y][px].fg = color;
            }
        }
    }

    void drawVerticalLine(int x, int y, int length, char ch = '|', Color color = Color::Default)
    {
        for (int i = 0; i < length; ++i)
        {
            int py = y + i;
            if (x >= 0 && x < width && py >= 0 && py < height)
            {
                buffer[py][x].ch = ch;
                buffer[py][x].fg = color;
            }
        }
    }

    void drawBox(int x, int y, int w, int h, Color color = Color::Default)
    {
        drawHorizontalLine(x, y, w, '-', color);
        drawHorizontalLine(x, y + h - 1, w, '-', color);
        drawVerticalLine(x, y, h, '|', color);
        drawVerticalLine(x + w - 1, y, h, '|', color);

        putChar(x, y, '+', color);
        putChar(x + w - 1, y, '+', color);
        putChar(x, y + h - 1, '+', color);
        putChar(x + w - 1, y + h - 1, '+', color);
    }



    void drawParagraph(int x, int y, int maxWidth, const std::string& text)
    {
        if (maxWidth <= 0) return;

        std::vector<std::string> words = splitWords(text);

        int currentY = y;
        std::string line;

        for (const auto& word : words)
        {
            if (line.empty())
            {
                line = word;
            }
            else if (static_cast<int>(line.size() + 1 + word.size()) <= maxWidth and word != "\n")
            {
                line += ' ';
                line += word;
            }
            else
            {
                drawText(x, currentY, line);
                ++currentY;
                line = word;

                if (word == "\n") { line = ""; }
            }
        }

        if (!line.empty())
        {
            drawText(x, currentY, line);
        }
    }

    void drawMenu(int x, int y, const std::vector<std::string>& options, int selected)
    {
        for (int i = 0; i < static_cast<int>(options.size()); ++i)
        {
            Color color = (i == selected) ? Color::Green : Color::Default;
            std::string prefix = (i == selected) ? "> " : "  ";
            drawText(x, y + i, prefix + options[i], color);
        }
    }

    std::string makeBar(int current, int maxValue, int barWidth) const
    {
        if (maxValue <= 0)
        {
            return "[" + std::string(barWidth, '.') + "]";
        }

        current = std::clamp(current, 0, maxValue);
        int filled = current * barWidth / maxValue;

        return "[" + std::string(filled, '#') + std::string(barWidth - filled, '.') + "]";
    }

    std::vector<std::string> splitWords(const std::string& text) const
    {
        std::vector<std::string> words;
        std::string current;

        for (char ch : text)
        {
            if (ch == ' ' || ch == '\t')
            {
                if (!current.empty())
                {
                    words.push_back(current);
                    current.clear();
                }
            }
            else
            {
                current += ch;
            }
        }

        if (!current.empty())
        {
            words.push_back(current);
        }

        return words;
    }

private:
    void drawScenePanel(int x, int y, int w, int h)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Scene");

        drawText(x + 4, y + 4, "########################");
        drawText(x + 4, y + 5, "#                      #");
        drawText(x + 4, y + 6, "#                      #");
        drawText(x + 4, y + 7, "#         @            #");
        drawText(x + 4, y + 8, "#                      #");
        drawText(x + 4, y + 9, "#              ?       #");
        drawText(x + 4, y + 10, "#                      #");
        drawText(x + 4, y + 11, "########################");

        drawText(x + 4, y + 14, "@ : Player");
        drawText(x + 4, y + 15, "? : Item");
    }

    void drawStatusPanel(int x, int y, int w, int h, const Player& player)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Status");
        drawText(x + 2, y + 3, "Name : " + player.name);

        drawText(x + 2, y + 4, "HP   : ");
        drawText(x + 9, y + 4, std::to_string(player.hp), Color::Red);
        drawText(x + 12, y + 4, "/" + std::to_string(player.maxHp));
        drawText(x + 2, y + 5, makeBar(player.hp, player.maxHp, 20));

        drawText(x + 2, y + 6, "ATK  : " + player.baseAttack);
        drawText(x + 2, y + 7, "SPEED: " + player.speed);

        drawText(x + 2, y + 9, "EXP  : ");
        drawText(x + 9, y + 9, std::to_string(player.exp), Color::Cyan);
        drawText(x + 12, y + 9, "/" + std::to_string(player.maxExp));
        drawText(x + 2, y + 10, makeBar(player.exp, player.maxExp, 20));

        drawText(x + 2, y + 11, "Gold : " + std::to_string(player.gold));
    }

    void drawDescriptionPanel(int x, int y, int w, int h, const std::string& description)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Description");
        drawParagraph(x + 2, y + 2, w - 4, description);
    }

    void drawChoicePanel(int x, int y, int w, int h,
        const std::vector<std::string>& options,
        int selectedIndex)
    {
        drawBox(x, y, w, h);
        drawText(x + 2, y + 1, "Choices");
        drawMenu(x + 2, y + 2, options, selectedIndex);
    }
};
enum class KeyInput {
    up,
    down,
    enter,
    quit,
    none
};

int getCommand() {
    if (_kbhit()) {
        return _getch();
    }
    return -1;
}

int main()
{
    int val = 133, maxVal = 200;
    int percent = ((double)val / maxVal) * 100;
    std::cout << percent << std::endl;

    Player player;
    player.name = "플레이어";
    player.hp = 100;
    player.maxHp = 200;
    player.baseAttack = 50;
    player.speed = 6;
    player.exp = 50;
    player.maxExp = 120;
    player.gold = 30;

    SceneData scene;
    scene.sceneImage = SceneImageData::squid();
    scene.description = "살짝 열린 문이 보입니다.. 어떻게 하시겟습니까?";
    scene.options = {
        "들어간다.",
        "들어가지 않는다.",
        "귀를 기울여본다.",
    };
    scene.selectedIndex = 0;

    ConsoleRenderer renderer(100, 28);
    //색이 적용되지만 다루기가 어려움
    //ConsoleRenderer_Color renderer(100, 28);

    bool running = true;

    while (running)
    {
        renderer.render(player, scene);

        std::cout << "\n상하 방향키로 이동, 엔터로 선택, Q로 종료. ";
        KeyInput keyInput = KeyInput::none;
        do {
            //입력값은 아스키 코드.
            int input = getCommand();
            if (input == 224) {
                int inputDirection = getCommand();
                if (inputDirection == 72) {
                    keyInput = KeyInput::up;
                }
                else if (inputDirection == 80) {
                    keyInput = KeyInput::down;
                }
            }
            else if (input == 13) {
                keyInput = KeyInput::enter;
            }
            else if (input == 81 or input == 113) {
                keyInput = KeyInput::quit;
            }
        } while (keyInput == KeyInput::none);


        //if (input == 'w' || input == 'W')
        if (keyInput == KeyInput::up)
        {
            --scene.selectedIndex;
            if (scene.selectedIndex < 0)
            {
                scene.selectedIndex = static_cast<int>(scene.options.size()) - 1;
            }
        }
        //else if (input == 's' || input == 'S')
        else if (keyInput == KeyInput::down)
        {
            ++scene.selectedIndex;
            if (scene.selectedIndex >= static_cast<int>(scene.options.size()))
            {
                scene.selectedIndex = 0;
            }
        }
        //else if (input == 'e' || input == 'E')
        else if (keyInput == KeyInput::enter)
        {
            switch (scene.selectedIndex)
            {
            case 0:
                scene.description = "당신은 문을 열고 들어갑니다..";
                break;
            case 1:
                scene.description = "당신은 문을 등지고 반대편으로 뛰어갑니다.";
                break;
            case 2:
                scene.description = "당신은 문뒤에 몸을 숨기고 문틈으로 귀를 귀울입니다...";
                break;
            }
        }
        //else if (input == 'q' || input == 'Q')
        else if (keyInput == KeyInput::quit)
        {
            running = false;
        }
    }

    return 0;
}