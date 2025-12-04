#include "sqlbase.h"


int main(int argc, char* argv[])
{
    if (argc > 1) {
        SQLBase mysql;
        int mode = atoi(argv[1]);
        switch (mode) {
        case 1: {
            mysql.CreateTable();
            std::cout << "Done..";
            break;
        }
        case 2: {
            if (argc != 5) {
                std::cout << "Incorrect number of parametrs";
            }
            else {
                mysql.SendRow(Row(QString::fromUtf8(argv[2]), QDate::fromString(argv[3], "yyyy-MM-dd"), ((argv[4] == "male") ? male : female)));
                std::cout << "Done..";
            }
            break;
        }
        case 3: {
            QVector<Row>* it = mysql.SelectAllUnic();
            for (int i = 0; i < it->size(); ++i) {
                (*it)[i].Write();
            }
            break;
        }
        case 4: {
            mysql.BatchLoad(Row::Generate());
            std::cout << "Done..";
            break;
        }
        case 5: {
            QVector<Row>* it = mysql.SelectMale();
            for (int i = 0; i < it->size(); ++i) {
                (*it)[i].Write();
            }
            break;
        }
        case 6:
            mysql.Optimize();
        }
    }
    else {
        std::cout << "Mode is not selected. end..";
    }

    getchar();
    return 0;
}
