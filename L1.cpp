#include <iostream>
#include <fstream>

struct GameState {
    int year;
    int population;
    int wheat;
    int land;
    int starved;
    int arrived;
    int harvestPerAcre;
    int ratsAte;
    bool plague;
    int totalStarved;
    int totalYears;
};

int randomRange(int min, int max) {
    return min + rand() % (max - min + 1);
}

void saveGame(const GameState& state) {
    std::ofstream file("egypt_save.dat");
    file << state.year << " " << state.population << " " << state.wheat << " " << state.land << " ";
    file << state.starved << " " << state.arrived << " " << state.harvestPerAcre << " " << state.ratsAte << " ";
    file << state.plague << " " << state.totalStarved << " " << state.totalYears;
    file.close();
}

bool loadGame(GameState& state) {
    std::ifstream file("egypt_save.dat");
    if (!file.is_open()) return false;
    file >> state.year >> state.population >> state.wheat >> state.land;
    file >> state.starved >> state.arrived >> state.harvestPerAcre >> state.ratsAte;
    file >> state.plague >> state.totalStarved >> state.totalYears;
    file.close();
    return true;
}

void deleteSave() {
    remove("egypt_save.dat");
}

int getInput(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Введите целое число!\n";
        }
        else {
            return value;
        }
    }
}

void printReport(const GameState& state, int landPrice) {
    std::cout << "\nМой повелитель, соизволь поведать тебе\n";
    std::cout << "в году " << state.year << " твоего высочайшего правления\n";

    if (state.starved > 0)
        std::cout << state.starved << " человек умерли с голоду";
    if (state.arrived > 0) {
        if (state.starved > 0) std::cout << ", и ";
        std::cout << state.arrived << " человек прибыли в наш великий город";
    }
    if (state.starved > 0 || state.arrived > 0) std::cout << ";\n";

    if (state.plague)
        std::cout << "Чума уничтожила половину населения;\n";

    std::cout << "Население города сейчас составляет " << state.population << " человек;\n";
    std::cout << "Мы собрали " << state.harvestPerAcre * state.land << " бушелей пшеницы, по " << state.harvestPerAcre << " бушеля с акра;\n";
    std::cout << "Крысы истребили " << state.ratsAte << " бушелей пшеницы, оставив " << state.wheat << " бушеля в амбарах;\n";
    std::cout << "Город сейчас занимает " << state.land << " акров;\n";
    std::cout << "1 акр земли стоит сейчас " << landPrice << " бушелей.\n";
}

void printFinalScore(double avgStarved, double landPerPerson) {
    std::cout << "\n=== Итоги правления ===\n";
    std::cout << "Среднегодовой процент умерших от голода: " << avgStarved * 100 << "%\n";
    std::cout << "Акров земли на одного жителя: " << landPerPerson << "\n\n";

    if (avgStarved > 0.33 && landPerPerson < 7) {
        std::cout << "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас их города. Теперь вы вынуждены влачить жалкое существование в изгнании\n";
    }
    else if (avgStarved > 0.10 && landPerPerson < 9) {
        std::cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем\n";
    }
    else if (avgStarved > 0.03 && landPerPerson < 10) {
        std::cout << "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, но многие хотели бы увидеть вас во главе города снова\n";
    }
    else {
        std::cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше\n";
    }
}

int main() {
    srand((unsigned)time(0));
    setlocale(LC_ALL, "ru");

    GameState state;
    bool loaded = false;

    if (loadGame(state)) {
        std::cout << "Найдено сохранение. Продолжить игру? (1 - да, 0 - нет): ";
        int choice;
        std::cin >> choice;
        if (choice == 1) {
            loaded = true;
        }
    }

    if (!loaded) {
        state.year = 1;
        state.population = 100;
        state.wheat = 2800;
        state.land = 1000;
        state.starved = 0;
        state.arrived = 0;
        state.harvestPerAcre = 3;
        state.ratsAte = 0;
        state.plague = false;
        state.totalStarved = 0;
        state.totalYears = 0;
    }

    while (state.year <= 10 && state.population > 0) {
        int landPrice = randomRange(17, 26);

        printReport(state, landPrice);

        std::cout << "\nЧто пожелаешь, повелитель?\n";
        std::cout << "(Введите -1 чтобы сохранить и выйти)\n";

        int buyLand, sellLand, feedWheat, plantLand;

        while (true) {
            buyLand = getInput("Сколько акров земли повелеваешь купить? ");
            if (buyLand == -1) {
                saveGame(state);
                std::cout << "Игра сохранена. До свидания!\n";
                return 0;
            }
            if (buyLand < 0) {
                std::cout << "Нельзя купить отрицательное количество акров!\n";
                continue;
            }
            if (buyLand * landPrice > state.wheat) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.wheat << " бушелей пшеницы!\n";
                continue;
            }
            break;
        }

        state.wheat -= buyLand * landPrice;
        state.land += buyLand;

        while (true) {
            sellLand = getInput("Сколько акров земли повелеваешь продать? ");
            if (sellLand == -1) {
                saveGame(state);
                std::cout << "Игра сохранена. До свидания!\n";
                return 0;
            }
            if (sellLand < 0) {
                std::cout << "Нельзя продать отрицательное количество акров!\n";
                continue;
            }
            if (sellLand > state.land) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.land << " акров земли!\n";
                continue;
            }
            break;
        }

        state.wheat += sellLand * landPrice;
        state.land -= sellLand;

        while (true) {
            feedWheat = getInput("Сколько бушелей пшеницы повелеваешь съесть? ");
            if (feedWheat == -1) {
                saveGame(state);
                std::cout << "Игра сохранена. До свидания!\n";
                return 0;
            }
            if (feedWheat < 0) {
                std::cout << "Нельзя съесть отрицательное количество пшеницы!\n";
                continue;
            }
            if (feedWheat > state.wheat) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.wheat << " бушелей пшеницы!\n";
                continue;
            }
            break;
        }

        state.wheat -= feedWheat;

        while (true) {
            plantLand = getInput("Сколько акров земли повелеваешь засеять? ");
            if (plantLand == -1) {
                saveGame(state);
                std::cout << "Игра сохранена. До свидания!\n";
                return 0;
            }
            if (plantLand < 0) {
                std::cout << "Нельзя засеять отрицательное количество акров!\n";
                continue;
            }
            if (plantLand > state.land) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.land << " акров земли!\n";
                continue;
            }
            if (plantLand * 0.5 > state.wheat) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.wheat << " бушелей пшеницы для семян!\n";
                continue;
            }
            if (plantLand > state.population * 10) {
                std::cout << "О, повелитель, пощади нас! У нас только " << state.population << " человек для обработки земли!\n";
                continue;
            }
            break;
        }

        state.wheat -= (int)(plantLand * 0.5);

        state.harvestPerAcre = randomRange(1, 6);
        int harvested = plantLand * state.harvestPerAcre;
        state.wheat += harvested;

        state.ratsAte = randomRange(0, (int)(0.07 * state.wheat));
        state.wheat -= state.ratsAte;

        int fed = feedWheat / 20;
        state.starved = state.population - fed;
        if (state.starved < 0) state.starved = 0;

        if (state.starved > 0) {
            double starvedPercent = (double)state.starved / state.population;
            if (starvedPercent > 0.45) {
                std::cout << "\nВы уморили голодом " << state.starved << " человек за один год!\n";
                std::cout << "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас их города.\n";
                deleteSave();
                return 0;
            }
        }

        state.totalStarved += state.starved;
        state.population -= state.starved;

        state.arrived = state.starved / 2 + (5 - state.harvestPerAcre) * state.wheat / 600 + 1;
        if (state.arrived < 0) state.arrived = 0;
        if (state.arrived > 50) state.arrived = 50;
        state.population += state.arrived;

        state.plague = (randomRange(1, 100) <= 15);
        if (state.plague) {
            state.population /= 2;
        }

        state.totalYears++;
        state.year++;

        if (state.population <= 0) {
            std::cout << "\nВсе жители города погибли. Игра окончена.\n";
            deleteSave();
            return 0;
        }
    }

    double avgStarved = (state.totalYears > 0) ? (double)state.totalStarved / (state.totalYears * 100) : 0;
    double landPerPerson = (state.population > 0) ? (double)state.land / state.population : 0;

    printFinalScore(avgStarved, landPerPerson);
    deleteSave();

    return 0;
}
