-- Набор из 10 различных SQL-запросов к БД «Почтовая служба» (PostgreSQL 16)

-- Запрос 1 (INNER JOIN + WHERE + ORDER BY): активные (не доставленные) отправления
SELECT s.tracking_number,
       cs.full_name AS sender,
       cr.full_name AS recipient,
       po.city      AS dest_city,
       t.name       AS tariff,
       s.weight_kg,
       s.total_cost,
       s.status
FROM shipments s
INNER JOIN clients      cs ON cs.client_id = s.sender_id
INNER JOIN clients      cr ON cr.client_id = s.recipient_id
INNER JOIN post_offices po ON po.office_id = s.dest_office_id
INNER JOIN tariffs      t  ON t.tariff_id  = s.tariff_id
WHERE s.status <> 'доставлено'
ORDER BY s.created_at DESC;

-- Запрос 2 (LEFT JOIN + GROUP BY + COUNT/SUM/AVG): статистика по всем отделениям отправления
SELECT po.postal_code,
       po.city,
       COUNT(s.shipment_id)               AS shipment_count,
       COALESCE(SUM(s.total_cost), 0.00)  AS total_revenue,
       COALESCE(ROUND(AVG(s.weight_kg), 2), 0.00) AS avg_weight_kg
FROM post_offices po
LEFT JOIN shipments s ON s.origin_office_id = po.office_id
GROUP BY po.office_id, po.postal_code, po.city
ORDER BY total_revenue DESC, po.postal_code;

-- Запрос 3 (INNER JOIN + WHERE + GROUP BY + HAVING): популярные высокодоходные тарифы
SELECT t.name AS tariff_name,
       COUNT(s.shipment_id) AS orders_cnt,
       SUM(s.total_cost)    AS revenue_rub,
       MAX(s.weight_kg)     AS max_parcel_kg
FROM tariffs t
INNER JOIN shipments s ON s.tariff_id = t.tariff_id
WHERE s.weight_kg >= 1.00
GROUP BY t.tariff_id, t.name
HAVING COUNT(s.shipment_id) >= 2 AND SUM(s.total_cost) > 2000.00
ORDER BY revenue_rub DESC;

-- Запрос 4 (RIGHT JOIN + GROUP BY): активность всех сотрудников, включая стажёров без операций
SELECT e.full_name,
       e.position,
       po.city,
       COUNT(te.event_id) AS handled_events
FROM tracking_events te
RIGHT JOIN employees    e  ON e.employee_id = te.employee_id
INNER JOIN post_offices po ON po.office_id  = e.office_id
GROUP BY e.employee_id, e.full_name, e.position, po.city
ORDER BY handled_events DESC, e.full_name;

-- Запрос 5 (FULL OUTER JOIN): сопоставление всех клиентов с их отправлениями (в т.ч. без отправлений)
SELECT c.full_name AS client_name,
       COALESCE(s.tracking_number, 'нет отправлений') AS tracking_number,
       COALESCE(s.status, '-')                        AS status
FROM clients c
FULL OUTER JOIN shipments s ON s.sender_id = c.client_id
ORDER BY c.full_name, s.tracking_number;

-- Запрос 6 (Скалярный подзапрос в WHERE): отправления дороже средней стоимости по базе
SELECT s.tracking_number,
       t.name AS tariff,
       s.weight_kg,
       s.total_cost,
       (SELECT ROUND(AVG(total_cost), 2) FROM shipments) AS avg_cost_all
FROM shipments s
INNER JOIN tariffs t ON t.tariff_id = s.tariff_id
WHERE s.total_cost > (SELECT AVG(total_cost) FROM shipments)
ORDER BY s.total_cost DESC;

-- Запрос 7 (Многотабличный JOIN 4 таблиц + фильтрация по трек-номеру, в C++ через PQexecParams с $1)
SELECT s.tracking_number,
       te.event_time,
       te.event_status,
       po.city || ' (' || po.postal_code || ')' AS office,
       e.full_name AS employee
FROM tracking_events te
INNER JOIN shipments    s  ON s.shipment_id  = te.shipment_id
INNER JOIN post_offices po ON po.office_id   = te.office_id
INNER JOIN employees    e  ON e.employee_id  = te.employee_id
WHERE s.tracking_number = 'RU-2026-0001'
ORDER BY te.event_time ASC;

-- Запрос 8 (Поиск дубликатов через GROUP BY + HAVING COUNT(*) > 1): клиенты с одинаковым телефоном
SELECT phone,
       COUNT(*) AS duplicates_cnt,
       STRING_AGG(full_name, '; ' ORDER BY client_id) AS matching_clients
FROM clients
GROUP BY phone
HAVING COUNT(*) > 1;

-- Запрос 9 (CTE WITH + оконная функция DENSE_RANK): рейтинг городов назначения по весу и выручке
WITH city_stats AS (
    SELECT po.city,
           COUNT(s.shipment_id) AS incoming_cnt,
           SUM(s.weight_kg)     AS total_weight_kg,
           SUM(s.total_cost)    AS total_revenue
    FROM shipments s
    INNER JOIN post_offices po ON po.office_id = s.dest_office_id
    GROUP BY po.city
)
SELECT DENSE_RANK() OVER (ORDER BY total_weight_kg DESC) AS weight_rank,
       city,
       incoming_cnt,
       total_weight_kg,
       total_revenue
FROM city_stats
ORDER BY weight_rank, city;

-- Запрос 10 (Единая транзакция DML с откатом: INSERT + UPDATE + SELECT + DELETE + ROLLBACK)
BEGIN;
INSERT INTO tracking_events (shipment_id, office_id, employee_id, event_status, event_time, comment)
SELECT shipment_id, dest_office_id, 1, 'Вручено адресату', TIMESTAMP '2026-12-12 13:30:00', 'Контрольная выдача по ЛР6'
FROM shipments
WHERE tracking_number = 'RU-2026-0004';

UPDATE shipments
SET status = 'доставлено'
WHERE tracking_number = 'RU-2026-0004';

SELECT s.tracking_number,
       s.status,
       te.event_status,
       te.event_time,
       te.comment
FROM shipments s
INNER JOIN tracking_events te ON te.shipment_id = s.shipment_id
WHERE s.tracking_number = 'RU-2026-0004'
ORDER BY te.event_time;

DELETE FROM tracking_events
WHERE event_id = currval(pg_get_serial_sequence('tracking_events', 'event_id'));
ROLLBACK;
