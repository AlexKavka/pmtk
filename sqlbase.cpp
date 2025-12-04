#include "sqlbase.h"
#include <QRandomGenerator>

Row::Row() {

}

Row::Row(QString nam, QDate date, QGender g) {
    name = nam;
    birth = date;
    gender = g;
}

void Row::Write() {
    std::cout << name.toStdString() << " " << birth.toString("dd-MM-yyyy").toStdString() << " " << ((gender == male) ? "male" : "female") << std::endl;
}

int Row::Old(QDate date) {
    QDate now = QDate::currentDate();
    int old = (date.year() - now.year() < 0) ? 0 : date.year() - now.year();
    if (now.month() < date.month()) {
        old = (old > 0) ? old-- : 0;
    }
    else if (now.month() == date.month()) {
        if (now.day() < date.day()) old = (old > 0) ? old-- : 0;
    }
    return old;
}

QVector<Row>* Row::Generate() {
    QMap<QChar, QVector<QString>> lastNameMap = {
        {'A', {"Adams", "Anderson", "Allen", "Alexander", "Andrews",
               "Armstrong", "Arnold", "Austin", "Avery", "Ashley"}},

        {'B', {"Brown", "Baker", "Bell", "Brooks", "Bennett",
               "Butler", "Barnes", "Bailey", "Bishop", "Bradley"}},

        {'C', {"Clark", "Campbell", "Carter", "Collins", "Cook",
               "Cooper", "Cox", "Cunningham", "Carr", "Crawford"}},

        {'D', {"Davis", "Dixon", "Daniels", "Duncan", "Dunn",
               "Douglas", "Day", "Dean", "Dawson", "Dixon"}},

        {'E', {"Edwards", "Evans", "Elliott", "Ellis", "Erickson",
               "Eaton", "Estrada", "Espinoza", "English", "Ewing"}},

        {'F', {"Ford", "Fisher", "Ferguson", "Foster", "Franklin",
               "Fox", "Fields", "Fleming", "Fletcher", "Floyd"}},

        {'G', {"Green", "Graham", "Grant", "Gibson", "Gordon",
               "Gardner", "Garrett", "Griffin", "Gray", "Gomez"}},

        {'H', {"Harris", "Hall", "Hughes", "Henderson", "Hill",
               "Howard", "Harrison", "Hayes", "Hunter", "Hansen"}},

        {'I', {"Irwin", "Ingram", "Ibarra", "Irvine", "Isaac",
               "Ivey", "Irving", "Irizarry", "Isbell", "Ireland"}},

        {'J', {"Johnson", "Jones", "Jackson", "James", "Jenkins",
               "Jordan", "Johnston", "Jefferson", "Jimenez", "Joseph"}},

        {'K', {"King", "Kelly", "Kennedy", "Knight", "Klein",
               "Keith", "Keller", "Knox", "Kramer", "Kumar"}},

        {'L', {"Lee", "Lewis", "Lopez", "Long", "Larson",
               "Lawrence", "Lane", "Lynch", "Lowe", "Lyons"}},

        {'M', {"Miller", "Moore", "Martin", "Mitchell", "Murphy",
               "Morgan", "Meyer", "Morris", "Mendoza", "Marshall"}},

        {'N', {"Nelson", "Nguyen", "Nichols", "Newman", "Norris",
               "Newton", "Nash", "Norton", "Nielsen", "Nunez"}},

        {'O', {"Owens", "Olson", "Ortiz", "Oliver", "Ortega",
               "Osborne", "O'Brien", "Owen", "O'Connor", "O'Neal"}},

        {'P', {"Parker", "Perez", "Phillips", "Patterson", "Peterson",
               "Price", "Perry", "Powell", "Palmer", "Pierce"}},

        {'Q', {"Quinn", "Quintero", "Quintana", "Quiroz", "Quick",
               "Qualls", "Quigley", "Queen", "Qureshi", "Quinones"}},

        {'R', {"Robinson", "Rodriguez", "Roberts", "Richardson", "Rivera",
               "Reed", "Reyes", "Rogers", "Russell", "Ramos"}},

        {'S', {"Smith", "Scott", "Stewart", "Sanchez", "Sanders",
               "Simmons", "Stephens", "Sullivan", "Stone", "Schmidt"}},

        {'T', {"Taylor", "Thomas", "Thompson", "Turner", "Torres",
               "Tucker", "Tyler", "Todd", "Tate", "Terry"}},

        {'U', {"Underwood", "Ulloa", "Upton", "Urban", "Urbina",
               "Urena", "Usher", "Upshaw", "Utley", "Umanzor"}},

        {'V', {"Vasquez", "Vargas", "Vega", "Vaughn", "Vincent",
               "Valdez", "Villa", "Vang", "Vogel", "Valencia"}},

        {'W', {"Williams", "Wilson", "Walker", "White", "Wright",
               "Wood", "Watson", "Ward", "Webb", "Wagner"}},

        {'X', {"Xu", "Xiong", "Xavier", "Xenos", "Xander"}},

        {'Y', {"Young", "Yang", "Yates", "York", "Yoder",
               "Yoon", "Yeager", "Ybarra", "Yazzie", "Yancey"}},

        {'Z', {"Zhang", "Zimmerman", "Zhao", "Zuniga", "Zavala",
               "Zamora", "Zhou", "Zhu", "Zheng", "Zarate"}}
    };

    QVector<QString> maleFirstNames = {
        "James", "John", "Robert", "Michael", "William",
        "David", "Richard", "Charles", "Joseph", "Thomas",
        "Christopher", "Daniel", "Matthew", "Anthony", "Donald",
        "Mark", "Paul", "Steven", "Andrew", "Kenneth",
        "George", "Joshua", "Kevin", "Brian", "Edward",
        "Ronald", "Timothy", "Jason", "Jeffrey", "Ryan",
        "Jacob", "Gary", "Nicholas", "Eric", "Jonathan",
        "Stephen", "Larry", "Justin", "Scott", "Brandon",
        "Benjamin", "Samuel", "Gregory", "Alexander", "Frank",
        "Patrick", "Raymond", "Jack", "Dennis", "Jerry",
        "Tyler", "Aaron", "Henry", "Douglas", "Peter",
        "Adam", "Nathan", "Zachary", "Walter", "Kyle"
    };

    QVector<QString> femaleFirstNames = {
        "Mary", "Patricia", "Jennifer", "Linda", "Elizabeth",
        "Barbara", "Susan", "Jessica", "Sarah", "Karen",
        "Nancy", "Margaret", "Lisa", "Betty", "Dorothy",
        "Sandra", "Ashley", "Kimberly", "Donna", "Emily",
        "Michelle", "Carol", "Amanda", "Melissa", "Deborah",
        "Stephanie", "Rebecca", "Laura", "Sharon", "Cynthia",
        "Kathleen", "Helen", "Amy", "Angela", "Shirley",
        "Anna", "Brenda", "Pamela", "Nicole", "Ruth",
        "Katherine", "Samantha", "Christine", "Emma", "Catherine",
        "Debra", "Virginia", "Rachel", "Carolyn", "Janet",
        "Maria", "Heather", "Diane", "Julie", "Joyce",
        "Victoria", "Kelly", "Christina", "Joan", "Evelyn"
    };

    QVector<QString> maleMiddleNames = {
        "James", "John", "Robert", "Michael", "William",
        "David", "Richard", "Joseph", "Thomas", "Charles",
        "Christopher", "Daniel", "Matthew", "Anthony", "Donald",
        "Mark", "Paul", "Steven", "Andrew", "Kenneth",
        "George", "Joshua", "Kevin", "Brian", "Edward",
        "Ronald", "Timothy", "Jason", "Jeffrey", "Ryan",
        "Gary", "Jacob", "Nicholas", "Eric", "Stephen",
        "Jonathan", "Larry", "Justin", "Scott", "Brandon",
        "Frank", "Benjamin", "Gregory", "Raymond", "Samuel",
        "Patrick", "Alexander", "Jack", "Dennis", "Jerry",
        "Tyler", "Aaron", "Jose", "Henry", "Adam",
        "Douglas", "Nathan", "Peter", "Zachary", "Walter",
        "Kyle", "Harold", "Carl", "Jeremy", "Keith",
        "Roger", "Gerald", "Ethan", "Arthur", "Terry",
        "Christian", "Sean", "Lawrence", "Austin", "Joe",
        "Jesse", "Billy", "Jordan", "Bruce", "Albert",
        "Dylan", "Alan", "Juan", "Willie", "Gabriel",
        "Logan", "Wayne", "Ralph", "Roy", "Eugene",
        "Randy", "Vincent", "Russell", "Louis", "Philip",
        "Harry", "Bobby", "Johnny", "Shawn", "Clarence"
    };

    QVector<QString> femaleMiddleNames = {
        "Marie", "Ann", "Lynn", "Elizabeth", "Lee",
        "May", "Jane", "Louise", "Grace", "Rose",
        "Anne", "Kay", "Jean", "Claire", "Ellen",
        "Kate", "Sue", "Beth", "Rae", "Jo",
        "Gail", "Jaye", "June", "Paige", "Faith",
        "Hope", "Joy", "Skye", "Belle", "Dawn",
        "Pearl", "Ruby", "Jade", "Brooke", "Summer",
        "Autumn", "Winter", "Spring", "Rain", "Storm",
        "Wren", "Lane", "Shay", "Quinn", "Blair",
        "Sage", "Lane", "Bryn", "Wynn", "Fern",
        "Ivy", "Lily", "Rose", "Daisy", "Iris",
        "Violet", "Poppy", "Jasmine", "Holly", "Laurel",
        "Olive", "Ash", "Hazel", "Maple", "Willow",
        "Catherine", "Margaret", "Susan", "Patricia", "Linda",
        "Barbara", "Dorothy", "Helen", "Carol", "Ruth",
        "Sharon", "Deborah", "Laura", "Cynthia", "Amy",
        "Angela", "Kathleen", "Sandra", "Martha", "Brenda",
        "Pamela", "Nicole", "Christine", "Janet", "Frances",
        "Annmarie", "Mae", "Eve", "Faye", "Gayle"
    };

    QString alph = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    qint32 julianStart = QDate(2000, 1, 1).toJulianDay();
    qint32 julianEnd = QDate(2000, 1, 1).currentDate().toJulianDay();

    QVector<Row>* list = new QVector<Row>();

    for (int i = 0; i < 1000000; ++i) {
        QVector<QString>* lastname = &lastNameMap[alph[QRandomGenerator::global()->bounded(alph.size())]];
        QString FIO;
        QGender g;
        if (i % 2 == 0) {
            FIO = maleFirstNames[QRandomGenerator::global()->bounded(maleFirstNames.size())] + " "
                    + lastname->at(QRandomGenerator::global()->bounded(lastname->size())) + " "
                    + maleMiddleNames[QRandomGenerator::global()->bounded(maleMiddleNames.size())];
            g = male;
        }
        else {
            FIO = maleFirstNames[QRandomGenerator::global()->bounded(maleFirstNames.size())] + " "
                    + lastname->at(QRandomGenerator::global()->bounded(lastname->size())) + " "
                    + maleMiddleNames[QRandomGenerator::global()->bounded(maleMiddleNames.size())];
            g = female;
        }

        qint64 randomJulian = QRandomGenerator::global()->bounded(julianStart, julianEnd + 1);

        list->append(Row(FIO, QDate::fromJulianDay(randomJulian), g));
    }
    return list;
}

SQLBase::SQLBase()
{
    db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("workers");
    db.setUserName("root");
    db.setPassword("password");
}

bool SQLBase::CreateTable()
{
    if (db.open()) {
        QSqlQuery query(db);

        QString sql =
        "CREATE TABLE IF NOT EXISTS persons ("
        "id INT AUTO_INCREMENT PRIMARY KEY, "
        "name VARCHAR(100) NOT NULL, "
        "birth_date DATE NOT NULL, "
        "gender ENUM('male', 'female') NOT NULL "
        ")";

        if (!query.exec(sql)) {
            qDebug() << "Error:" << query.lastError().text();
            return false;
        }
        return true;
    }
    return false;
}

bool SQLBase::Optimize() {
    if (db.open()) {
        QSqlQuery query(db);

        QString sql =
                "ALTER TABLE persons"
                "ADD COLUMN name_init CHAR(1)"
                "AS (UPPER(SUBSTRING(name, 1, 1))) STORED;"

                "ALTER TABLE persons "
                "DROP PRIMARY KEY,"
                "ADD PRIMARY KEY (id, name_init);"

                "ALTER TABLE persons "
                "PARTITION BY LIST COLUMNS(name_init) ("
                    "PARTITION A VALUES IN ('A'),"
                    "PARTITION B VALUES IN ('B'),"
                    "PARTITION C VALUES IN ('C'),"
                    "PARTITION D VALUES IN ('D'),"
                    "PARTITION E VALUES IN ('E'),"
                    "PARTITION F VALUES IN ('F'),"
                    "PARTITION G VALUES IN ('G'),"
                    "PARTITION H VALUES IN ('H'),"
                    "PARTITION I VALUES IN ('I'),"
                    "PARTITION J VALUES IN ('J'),"
                    "PARTITION K VALUES IN ('K'),"
                    "PARTITION L VALUES IN ('L'),"
                    "PARTITION M VALUES IN ('M'),"
                    "PARTITION N VALUES IN ('N'),"
                    "PARTITION O VALUES IN ('O'),"
                    "PARTITION P VALUES IN ('P'),"
                    "PARTITION Q VALUES IN ('Q'),"
                    "PARTITION R VALUES IN ('R'),"
                    "PARTITION S VALUES IN ('S'),"
                    "PARTITION T VALUES IN ('T'),"
                    "PARTITION U VALUES IN ('U'),"
                    "PARTITION V VALUES IN ('V'),"
                    "PARTITION W VALUES IN ('W'),"
                    "PARTITION X VALUES IN ('X'),"
                    "PARTITION Y VALUES IN ('Y'),"
                    "PARTITION Z VALUES IN ('Z'),"
                ");";

        if (!query.exec(sql)) {
            qDebug() << "Error:" << query.lastError().text();
            return false;
        }
        return true;
    }
    return false;
}

bool SQLBase::BatchLoad(QVector<Row>* data) {
    QElapsedTimer timer;
    timer.start();

    if (db.open()) {
        const QString tempFilePath = "C:/ProgramData/MySQL/MySQL Server 8.0/Uploads/tmp.csv";

        QFile file(tempFilePath);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Cannot open temp file";
            return false;
        }

        QTextStream out(&file);
        out.setCodec("UTF-8");


        QSqlQuery query(db);

        for (const auto& row : *data) {
            out << row.name << ","
                << row.birth.toString(Qt::ISODate) << ","
                << (row.gender == male ? "male" : "female") << "\n";
        }
        file.close();

        QString sql = QString(R"(
            LOAD DATA INFILE '%1'
            INTO TABLE persons
            CHARACTER SET utf8mb4
            FIELDS TERMINATED BY ','
            LINES TERMINATED BY '\n'
            (name, birth_date, @g)
            SET gender = TRIM(TRAILING '\r' FROM @g)
        )").arg(tempFilePath);


        if (!query.exec(sql)) {
            qDebug() << "LOAD DATA INFILE failed:" << query.lastError();
            QFile::remove(tempFilePath);
            return false;
        }


        QFile::remove(tempFilePath);
    }
    qint64 elapsed = timer.elapsed();
    qDebug() << "Time:" << elapsed << "ms";
    return true;
}

bool SQLBase::SendRow(Row insert) {
    if (db.open()) {
        QSqlQuery query;

        query.prepare("INSERT INTO persons (name, birth_date, gender) "
                     "VALUES (:name, :birth_date, :gender)");

        query.bindValue(":name", insert.name);
        query.bindValue(":birth_date", insert.birth);
        query.bindValue(":gender", (insert.gender == male) ? "male" : "female");

        if (!query.exec()) {
           qDebug() << "Ошибка вставки:" << query.lastError().text();
           return false;
        }
    }
}

QVector<Row>* SQLBase::SelectAllUnic() {
    QVector<Row> *res = new QVector<Row>();
    if (db.open()) {
        QSqlQuery query;

        query.prepare(
            "SELECT "
                "name,"
                "birth_date,"
                "SUBSTRING_INDEX(GROUP_CONCAT(gender ORDER BY id SEPARATOR ','), ',', 1) as gender, "
                "MIN(id) as id "
            "FROM persons "
            "GROUP BY name, birth_date "
            "ORDER BY name;"
                );


        if (query.exec()) {
            while (query.next()) {
                res->append(Row(query.value(0).toString(), query.value(1).toDate(), ((query.value(2) == "male") ? male : female) ));

            }
        }
        else {
            qDebug() << "Ошибка: " << query.lastError().text();
        }
    }
    return res;
}

QVector<Row>* SQLBase::SelectMale() {
    QElapsedTimer timer;
        timer.start();
    QVector<Row> *res = new QVector<Row>();
    if (db.open()) {
        QSqlQuery query;


/*
            query.prepare(
                    "SELECT "
                    "name,"
                    "birth_date,"
                    "gender "
                "FROM persons "
                "WHERE gender = 'male' AND name LIKE 'F%'"
                    );

*/
        query.prepare(
        "SELECT name, birth_date, gender FROM persons "
        "WHERE gender = 'male' "
          "AND name_init = 'F' "
                );

            if (query.exec()) {
                while (query.next()) {
                    res->append(Row(query.value(0).toString(), query.value(1).toDate(), ((query.value(2) == "male") ? male : female) ));
                }
            }
            else {
                qDebug() << "Ошибка: " << query.lastError().text();
            }

        }

    qint64 elapsed = timer.elapsed();
    qDebug() << "Time:" << elapsed << "ms";
    return res;
}
