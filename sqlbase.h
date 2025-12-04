#ifndef SQLBASE_H
#define SQLBASE_H

#include <iostream>
#include <QtSql>

enum QGender {
    male, female
};

class Row {
public:
    Row();
    Row(QString, QDate, QGender);
    void Write();
    static int Old(QDate);
    static QVector<Row>* Generate();

    unsigned int id;
    QDate birth;
    QString name;
    QGender gender;
    
};

class SQLBase
{
public:
    SQLBase();
    bool CreateTable();
    bool SendRow(Row);
    QVector<Row>* SelectAllUnic();
    QVector<Row>* SelectMale();
    bool BatchLoad(QVector<Row>*);
    bool Optimize();

private:
    QSqlDatabase db;
};

#endif // SQLBASE_H
