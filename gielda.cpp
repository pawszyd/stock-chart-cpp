//Pawel Szydlowski nr198277 EiT1 Gielda
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <ctime>

using namespace std;

struct StockData {
    char date[11];
    double open;
    double high;
    double low;
    double close;
};

void menu();

string getCurrentDateTime() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    char buffer[20];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);

    return buffer;
}

void logAction(const char* action) {
    ofstream logFile("logi.log", ios::app);
    if (logFile.is_open()) {
        logFile << getCurrentDateTime() << " - " << action << endl;
        logFile.close();
    } else {
        cout << "Nie udalo sie otworzyc pliku logi.log" << endl;
    }
}

void stockMarket(){
    cout << "Generowanie wykresu" << endl;
    cout << endl;
    logAction("Uruchomiono generowanie wykresu.");

    cout << "Czy chcesz wygenerowac wykres w trybie profesjonalnym?(T/N): ";
    char mode;
    cin >> mode;

    if(mode == 'n'){
        logAction("Wlaczono tryb normalny.");
    }else{
        logAction("Wlaczono tryb profesjonalny.");
    }

    string fileName;
    cout << "Podaj nazwe pliku, ktory chcesz otworzyc: ";
    cin >> fileName;

    logAction("Zaimportowano dane z pliku: intc_us_data.csv");
    
    fstream file;
    file.open(fileName, ios::in);

    if(file.good() == false){
        cout << "Nie mozna otworzyc pliku " << fileName << "." << endl;
    }

    char line[256];
    file.getline(line, sizeof(line));

    int max_rows = 200;

    StockData stockData[max_rows];

    int numRows = 0;

    while (file.getline(line, sizeof(line)) && numRows < max_rows) {
        stringstream ss(line);
        char dateStr[11], openStr[20], highStr[20], lowStr[20], closeStr[20], volumeStr[20];

        ss.getline(dateStr, sizeof(dateStr), ',');
        ss.getline(openStr, sizeof(openStr), ',');
        ss.getline(highStr, sizeof(highStr), ',');
        ss.getline(lowStr, sizeof(lowStr), ',');
        ss.getline(closeStr, sizeof(closeStr), ',');
        ss.getline(volumeStr, sizeof(volumeStr), ',');

        memcpy(stockData[numRows].date, dateStr, sizeof(stockData[numRows].date));
        stockData[numRows].open = stod(openStr);
        stockData[numRows].high = stod(highStr);
        stockData[numRows].low = stod(lowStr);
        stockData[numRows].close = stod(closeStr);

        ++numRows;
    }

    string outputFileName;
    cout << "Podaj nazwe pliku do ktorego chcesz wyeksportowac wykres: ";
    cin >> outputFileName;

    logAction("Wyeksportowanie danych do pliku: chart.txt");

    fstream file2;
    file2.open(outputFileName, ios::out);

    if(file2.good() == false){
        cout << "Nie mozna otworzyc pliku " << outputFileName << "." << endl;
    }else{
        cout << endl;
        cout << "Wykres zostal wygenerowany i wyeksportowany do pliku " << outputFileName << endl;
    }

    int candleHeight = 50;
    int chartWidth = 200;

    char chart[candleHeight][chartWidth];

    for (int i = 0; i < candleHeight; ++i) {
        for (int j = 0; j < chartWidth; ++j) {
            if(mode == 'n'){
                chart[i][j] = '-';
            }else{
                chart[i][j] = '.';
            }
        }
    }

    int high[chartWidth];
    int close[chartWidth];
    int open[chartWidth];
    int low[chartWidth];

    char color[chartWidth];

    for(int i = 0; i < chartWidth; i++){
        high[i] = (round(stockData[i].high)-10);
        close[i] = (round(stockData[i].close)-10);
        open[i] = (round(stockData[i].open)-10);
        low[i] = (round(stockData[i].low)-10);
        if(mode == 'n'){
            color[i] = (open[i] < close[i]) ? 'O' : '#';
        }else{
            color[i] = (open[i] < close[i]) ? char(178) : char(176);
        }
        

        for (int k = min(50 - high[i], 50 - low[i]); k <= max(50 - high[i], 50 - low[i]); ++k) {
            chart[k][i + 5] = '|';
        }

        for (int k = min(50 - open[i], 50 - close[i]); k <= max(50 - open[i], 50 - close[i]); ++k) {
            chart[k][i + 5] = color[i];
        }
    }

    for (int i = 0; i < 89; ++i) {
        chart[50 - high[i]][i + 5] = '|';
        chart[50 - low[i]][i + 5] = '|';
    }

    for (int i = 0; i < chartWidth; ++i) {
        chart[50 - open[i]][i + 5] = color[i];
        chart[50 - close[i]][i + 5] = color[i];
    }

    int startValue = 60;
    int rows = 50;
    for (int i = 0; i < rows; ++i) {
        chart[i][0] = char(186);
        chart[i][1] = '$';
        chart[i][2] = '0' + startValue / 10;
        chart[i][3] = '0' + startValue % 10;
        chart[i][4] = char(186);
        chart[i-1][399] = char(186);
        startValue--;
    }

    cout << char(201);
    cout << char(205);
    cout << char(205);
    cout << char(205);
    cout << char(203);

    for(int i = 0; i < chartWidth - 6; i++){
        cout << char(205);
    }
    cout << char(187) << endl;

    for( int i = 0; i < candleHeight; i++){
        for( int j = 0; j < chartWidth; j++ ){
            cout << chart[i][j];
        } cout << endl;
    }

    cout << char(204);
    cout << char(205);
    cout << char(205);
    cout << char(205);
    cout << char(202);
    cout << char(203);

    for(int i = 0; i < chartWidth - 7; i++){
        cout << char(205);
    }
    cout << char(185) << endl;
    
    cout << char(186);
    cout << "Date";
    cout << char(186);
    cout << "    ";
    for (int i = 5; i <= 115; i += 10) {
        cout << stockData[i].date + 5 << "          ";
    }
    cout << stockData[130].date + 5;
    cout << "    ";
    cout << char(186) << endl;

    cout << char(200);
    cout << char(205);
    cout << char(205);
    cout << char(205);
    cout << char(205);
    cout << char(202);

    for(int i = 0; i < chartWidth - 7; i++){
        cout << char(205);
    }
    cout << char(188) << endl;

    for( int i = 0; i < candleHeight; i++){
        for( int j = 0; j < chartWidth; j++ ){
            file2 << chart[i][j];
        } file2 << endl;
    }
    file2 << "         ";
    for (int i = 5; i <= 115; i += 10) {
        file2 << stockData[i].date + 5 << "          ";
    }
    file2 << stockData[130].date + 5;

    file2.close();

    cout << endl;

    file.close();

    int dddd;
    cin >> dddd;

    logAction("Zakończono działanie programu.");
}

void menu(){
    cout << "               Gielda" << endl;
    cout << "  ___  ____  ____  __    ____    __   " << endl;
    cout << " / __)(_  _)( ___)(  )  (  _ \\  /__\\  " << endl;
    cout << "( (_-. _)(_  )__)  )(__  )(_) )/(__)\\ " << endl;
    cout << " \\___/(____)(____)(____)(____/(__)(__)" << endl;
    cout << "(C) 2024 gielda by Pawel Szydlowski \\\\198277" << endl;
    cout << endl;
    cout << "Wpisz 'g', aby wygenerowac wykres." << endl;
    cout << "Wpisz 'q', aby zamknac program." << endl;

    cout << "Twoj wybor: ";
    char wybor;

    bool bul = true;

    while(bul){
        cin >> wybor;

        switch(wybor){
            case 'g':
                system("cls");
                stockMarket();
                bul = false;
                break;
            case 'q':
                logAction("Zakończono działanie programu.");
                system("cls");
                exit(0);
            default:
                cout << "Zly wybor, sprobuj jeszcze raz: ";
                break;
        }
    }
}

int main()
{
    logAction("Uruchomiono program.");
    menu();
}
