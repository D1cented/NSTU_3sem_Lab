//  работа № 6 «Базы данных» : «Почтовая служба» (postal_service)
#include <libpq-fe.h>

#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace {

// RAII-обёртки для гарантированного освобождения ресурсов libpq
using PgConnPtr = std::unique_ptr<PGconn, decltype(&PQfinish)>;
using PgResPtr = std::unique_ptr<PGresult, decltype(&PQclear)>;

// Подключение к postgreSQL
PgConnPtr connectDb(const std::string& conninfo) {
    PgConnPtr conn(PQconnectdb(conninfo.c_str()), &PQfinish);
    if (!conn || PQstatus(conn.get()) != CONNECTION_OK) {
        const std::string err = conn ? PQerrorMessage(conn.get()) : "out of memory";
        throw std::runtime_error("Ошибка подключения к PostgreSQL: " + err);
    }
    PQsetClientEncoding(conn.get(), "UTF8");
    return conn;
}

// Подсчёт отображаемой ширины UTF-8 строки для ровного табличного вывода
std::size_t utf8DisplayWidth(const std::string& s) {
    std::size_t count = 0;
    for (unsigned char ch : s) {
        if ((ch & 0xC0) != 0x80) ++count;
    }
    return count;
}
// Выравнивание через пробелы
void printPadded(const std::string& s, std::size_t targetWidth) {
    std::cout << s;
    const std::size_t len = utf8DisplayWidth(s);
    if (len < targetWidth) {
        std::cout << std::string(targetWidth - len, ' ');
    }
}

void printResultTable(PGresult* res) {
    const int cols = PQnfields(res);
    const int rows = PQntuples(res);
    if (cols == 0) {
        std::cout << "(команда выполнена успешно, строк затронуто: " << PQcmdTuples(res) << ")\n";
        return;
    }

    std::vector<std::size_t> widths(static_cast<std::size_t>(cols), 0);
    for (int c = 0; c < cols; ++c) {
        widths[c] = utf8DisplayWidth(PQfname(res, c));
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const std::string val = PQgetisnull(res, r, c) ? "NULL" : PQgetvalue(res, r, c);
            widths[c] = std::max(widths[c], utf8DisplayWidth(val));
        }
    }

    auto printRule = [&]() {
        std::cout << '+';
        for (std::size_t w : widths) std::cout << std::string(w + 2, '-') << '+';
        std::cout << '\n';
    };

    printRule();
    std::cout << '|';
    for (int c = 0; c < cols; ++c) {
        std::cout << ' ';
        printPadded(PQfname(res, c), widths[c]);
        std::cout << " |";
    }
    std::cout << '\n';
    printRule();

    for (int r = 0; r < rows; ++r) {
        std::cout << '|';
        for (int c = 0; c < cols; ++c) {
            const std::string val = PQgetisnull(res, r, c) ? "NULL" : PQgetvalue(res, r, c);
            std::cout << ' ';
            printPadded(val, widths[c]);
            std::cout << " |";
        }
        std::cout << '\n';
    }
    printRule();
    std::cout << "Строк получено: " << rows << "\n\n";
}
// Обработка select
void execSelect(PGconn* conn, const std::string& title, const std::string& sql) {
    std::cout << "### " << title << " ###\n";
    PgResPtr res(PQexec(conn, sql.c_str()), &PQclear);
    if (!res || PQresultStatus(res.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error("Ошибка SQL: " + std::string(PQerrorMessage(conn)));
    }
    printResultTable(res.get());
}
// Параметризованный запрос
void execParameterizedTrack(PGconn* conn, const std::string& title,
                            const std::string& trackingNumber) {
    std::cout << "### " << title << " (параметр: " << trackingNumber << ") ###\n";
    const char* sql =
        "SELECT s.tracking_number, te.event_time, te.event_status, "
        "       po.city || ' (' || po.postal_code || ')' AS office, "
        "       e.full_name AS employee "
        "FROM tracking_events te "
        "INNER JOIN shipments    s  ON s.shipment_id = te.shipment_id "
        "INNER JOIN post_offices po ON po.office_id  = te.office_id "
        "INNER JOIN employees    e  ON e.employee_id = te.employee_id "
        "WHERE s.tracking_number = $1 "
        "ORDER BY te.event_time ASC;";

    const char* params[1] = {trackingNumber.c_str()};
    PgResPtr res(PQexecParams(conn, sql, 1, nullptr, params, nullptr, nullptr, 0), &PQclear);
    if (!res || PQresultStatus(res.get()) != PGRES_TUPLES_OK) {
        throw std::runtime_error("Ошибка параметризованного SQL: " +
                                 std::string(PQerrorMessage(conn)));
    }
    printResultTable(res.get());
}
// Работа с транзакцией
void execDmlTransaction(PGconn* conn) {
    std::cout << "### Запрос 10: Транзакция INSERT + UPDATE + SELECT + DELETE + ROLLBACK ###\n";
    auto runCmd = [&](const char* sql) {
        PgResPtr r(PQexec(conn, sql), &PQclear);
        if (!r || PQresultStatus(r.get()) != PGRES_COMMAND_OK) {
            PQexec(conn, "ROLLBACK;");
            throw std::runtime_error("Ошибка DML: " + std::string(PQerrorMessage(conn)));
        }
    };

    runCmd("BEGIN;");

    PgResPtr insRes(
        PQexec(conn,
               "INSERT INTO tracking_events (shipment_id, office_id, employee_id, event_status, "
               "event_time, comment) "
               "SELECT shipment_id, dest_office_id, 1, 'Вручено адресату', "
               "TIMESTAMP '2026-12-12 13:30:00', 'Контрольная выдача по ЛР6' "
               "FROM shipments WHERE tracking_number = 'RU-2026-0004' "
               "RETURNING event_id;"),
        &PQclear);
    if (!insRes || PQresultStatus(insRes.get()) != PGRES_TUPLES_OK || PQntuples(insRes.get()) != 1) {
        PQexec(conn, "ROLLBACK;");
        throw std::runtime_error("Ошибка INSERT в транзакции DML: " +
                                 std::string(PQerrorMessage(conn)));
    }
    const std::string insertedEventId = PQgetvalue(insRes.get(), 0, 0);

    runCmd("UPDATE shipments SET status = 'доставлено' WHERE tracking_number = 'RU-2026-0004';");

    PgResPtr checkRes(
        PQexec(conn,
               "SELECT s.tracking_number, s.status, te.event_status, te.event_time, te.comment "
               "FROM shipments s "
               "INNER JOIN tracking_events te ON te.shipment_id = s.shipment_id "
               "WHERE s.tracking_number = 'RU-2026-0004' "
               "ORDER BY te.event_time;"),
        &PQclear);
    if (!checkRes || PQresultStatus(checkRes.get()) != PGRES_TUPLES_OK) {
        PQexec(conn, "ROLLBACK;");
        throw std::runtime_error("Ошибка SELECT в транзакции DML: " +
                                 std::string(PQerrorMessage(conn)));
    }
    printResultTable(checkRes.get());

    // Удаление созданной записи по event_id и полный откат транзакции (ROLLBACK)
    const char* delParams[1] = {insertedEventId.c_str()};
    PgResPtr delRes(
        PQexecParams(conn, "DELETE FROM tracking_events WHERE event_id = $1;",
                     1, nullptr, delParams, nullptr, nullptr, 0),
        &PQclear);
    if (!delRes || PQresultStatus(delRes.get()) != PGRES_COMMAND_OK) {
        PQexec(conn, "ROLLBACK;");
        throw std::runtime_error("Ошибка DELETE в транзакции DML: " +
                                 std::string(PQerrorMessage(conn)));
    }

    runCmd("ROLLBACK;");
    std::cout << "Запись event_id=" << insertedEventId
              << " удалена (DELETE), транзакция откатана (ROLLBACK) без изменения БД.\n\n";
}
// Маршрутизатор запросов
void runQueryById(PGconn* conn, int id) {
    switch (id) {
        case 1:
            execSelect(conn, "Запрос 1 (INNER JOIN + WHERE): активные отправления",
                       "SELECT s.tracking_number, cs.full_name AS sender, "
                       "       cr.full_name AS recipient, po.city AS dest_city, "
                       "       t.name AS tariff, s.weight_kg, s.total_cost, s.status "
                       "FROM shipments s "
                       "INNER JOIN clients      cs ON cs.client_id = s.sender_id "
                       "INNER JOIN clients      cr ON cr.client_id = s.recipient_id "
                       "INNER JOIN post_offices po ON po.office_id = s.dest_office_id "
                       "INNER JOIN tariffs      t  ON t.tariff_id  = s.tariff_id "
                       "WHERE s.status <> 'доставлено' "
                       "ORDER BY s.created_at DESC;");
            break;
        case 2:
            execSelect(conn, "Запрос 2 (LEFT JOIN + GROUP BY + COUNT/SUM/AVG): статистика отделений",
                       "SELECT po.postal_code, po.city, COUNT(s.shipment_id) AS cnt, "
                       "       COALESCE(SUM(s.total_cost), 0.00) AS revenue_rub, "
                       "       COALESCE(ROUND(AVG(s.weight_kg), 2), 0.00) AS avg_kg "
                       "FROM post_offices po "
                       "LEFT JOIN shipments s ON s.origin_office_id = po.office_id "
                       "GROUP BY po.office_id, po.postal_code, po.city "
                       "ORDER BY revenue_rub DESC, po.postal_code;");
            break;
        case 3:
            execSelect(conn, "Запрос 3 (WHERE + GROUP BY + HAVING + MAX): доходные тарифы",
                       "SELECT t.name AS tariff, COUNT(s.shipment_id) AS orders_cnt, "
                       "       SUM(s.total_cost) AS revenue_rub, MAX(s.weight_kg) AS max_kg "
                       "FROM tariffs t "
                       "INNER JOIN shipments s ON s.tariff_id = t.tariff_id "
                       "WHERE s.weight_kg >= 1.00 "
                       "GROUP BY t.tariff_id, t.name "
                       "HAVING COUNT(s.shipment_id) >= 2 AND SUM(s.total_cost) > 2000.00 "
                       "ORDER BY revenue_rub DESC;");
            break;
        case 4:
            execSelect(conn, "Запрос 4 (RIGHT JOIN + GROUP BY): активность всех сотрудников",
                       "SELECT e.full_name, e.position, po.city, COUNT(te.event_id) AS events "
                       "FROM tracking_events te "
                       "RIGHT JOIN employees    e  ON e.employee_id = te.employee_id "
                       "INNER JOIN post_offices po ON po.office_id  = e.office_id "
                       "GROUP BY e.employee_id, e.full_name, e.position, po.city "
                       "ORDER BY events DESC, e.full_name;");
            break;
        case 5:
            execSelect(conn, "Запрос 5 (FULL OUTER JOIN): клиенты и их отправления",
                       "SELECT c.full_name AS client, "
                       "       COALESCE(s.tracking_number, 'нет отправлений') AS track, "
                       "       COALESCE(s.status, '-') AS status "
                       "FROM clients c "
                       "FULL OUTER JOIN shipments s ON s.sender_id = c.client_id "
                       "ORDER BY c.full_name, s.tracking_number;");
            break;
        case 6:
            execSelect(conn, "Запрос 6 (Подзапрос в WHERE): отправления дороже среднего",
                       "SELECT s.tracking_number, t.name AS tariff, s.weight_kg, s.total_cost, "
                       "       (SELECT ROUND(AVG(total_cost), 2) FROM shipments) AS avg_all "
                       "FROM shipments s "
                       "INNER JOIN tariffs t ON t.tariff_id = s.tariff_id "
                       "WHERE s.total_cost > (SELECT AVG(total_cost) FROM shipments) "
                       "ORDER BY s.total_cost DESC;");
            break;
        case 7:
            execParameterizedTrack(conn, "Запрос 7 (JOIN 4 таблиц + PQexecParams): маршрут посылки",
                                   "RU-2026-0001");
            break;
        case 8:
            execSelect(conn, "Запрос 8 (Поиск дубликатов HAVING COUNT > 1): совпадение телефонов",
                       "SELECT phone, COUNT(*) AS duplicates_cnt, "
                       "       STRING_AGG(full_name, '; ' ORDER BY client_id) AS clients "
                       "FROM clients GROUP BY phone HAVING COUNT(*) > 1;");
            break;
        case 9:
            execSelect(conn, "Запрос 9 (CTE WITH + оконная DENSE_RANK): рейтинг городов назначения",
                       "WITH city_stats AS ( "
                       "  SELECT po.city, COUNT(s.shipment_id) AS parcels, "
                       "         SUM(s.weight_kg) AS weight_kg, SUM(s.total_cost) AS revenue "
                       "  FROM shipments s "
                       "  INNER JOIN post_offices po ON po.office_id = s.dest_office_id "
                       "  GROUP BY po.city "
                       ") "
                       "SELECT DENSE_RANK() OVER (ORDER BY weight_kg DESC) AS rank, "
                       "       city, parcels, weight_kg, revenue "
                       "FROM city_stats ORDER BY rank, city;");
            break;
        case 10:
            execDmlTransaction(conn);
            break;
        case 11:
            execParameterizedTrack(conn,
                                   "Проверка защиты от SQL-инъекции (PQexecParams)",
                                   "' OR '1'='1");
            break;
        default:
            std::cout << "Неизвестный номер команды.\n";
            break;
    }
}

}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::string conninfo = "host=127.0.0.1 port=5432 dbname=postal_service user=postal_app";
    if (const char* envConn = std::getenv("PG_CONNINFO")) {
        conninfo = envConn;
    }

    bool batchAll = false;
    int singleQuery = 0;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--all") {
            batchAll = true;
        } else if (arg == "--conninfo" && i + 1 < argc) {
            conninfo = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            singleQuery = std::stoi(argv[++i]);
        }
    }

    try {
        PgConnPtr conn = connectDb(conninfo);
        std::cout << "Подключение к PostgreSQL успешно установлено ("
                  << PQdb(conn.get()) << "@" << PQhost(conn.get()) << ":" << PQport(conn.get())
                  << ", версия сервера " << PQserverVersion(conn.get()) << ").\n\n";

        if (batchAll) {
            for (int q = 1; q <= 11; ++q) runQueryById(conn.get(), q);
            return 0;
        }
        if (singleQuery > 0) {
            runQueryById(conn.get(), singleQuery);
            return 0;
        }

        while (true) {
            std::cout << "Меню БД «Почтовая служба»:\n"
                      << "  1-10 - выполнить запрос по номеру\n"
                      << "  11   - тест защиты от SQL-инъекции (PQexecParams)\n"
                      << "  99   - выполнить все запросы подряд\n"
                      << "  0    - выход\n"
                      << "Выбор: ";
            int choice = -1;
            if (!(std::cin >> choice) || choice == 0) break;
            if (choice == 99) {
                for (int q = 1; q <= 11; ++q) runQueryById(conn.get(), q);
            } else {
                runQueryById(conn.get(), choice);
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
