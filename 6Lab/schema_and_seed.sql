-- Лабораторная работа № 6 «Базы данных» (PostgreSQL 16)
-- Тема БД: «Почтовая служба» (3-я нормальная форма, 6 связанных таблиц)

DROP TABLE IF EXISTS tracking_events CASCADE;
DROP TABLE IF EXISTS shipments CASCADE;
DROP TABLE IF EXISTS tariffs CASCADE;
DROP TABLE IF EXISTS clients CASCADE;
DROP TABLE IF EXISTS employees CASCADE;
DROP TABLE IF EXISTS post_offices CASCADE;

-- 1. Почтовые отделения
CREATE TABLE post_offices (
    office_id   SERIAL PRIMARY KEY,
    postal_code VARCHAR(10)  NOT NULL UNIQUE,
    city        VARCHAR(60)  NOT NULL,
    address     VARCHAR(120) NOT NULL,
    phone       VARCHAR(25)  NOT NULL
);

-- 2. Сотрудники отделений (связь N:1 с post_offices)
CREATE TABLE employees (
    employee_id SERIAL PRIMARY KEY,
    office_id   INTEGER      NOT NULL REFERENCES post_offices(office_id) ON DELETE RESTRICT,
    full_name   VARCHAR(100) NOT NULL,
    position    VARCHAR(60)  NOT NULL,
    hire_date   DATE         NOT NULL
);

-- 3. Клиенты (отправители и получатели)
CREATE TABLE clients (
    client_id SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    phone     VARCHAR(25)  NOT NULL,
    email     VARCHAR(80),
    address   VARCHAR(150) NOT NULL
);

-- 4. Тарифные планы доставки
CREATE TABLE tariffs (
    tariff_id     SERIAL PRIMARY KEY,
    name          VARCHAR(60)   NOT NULL UNIQUE,
    max_weight_kg NUMERIC(6,2)  NOT NULL CHECK (max_weight_kg > 0),
    base_price    NUMERIC(10,2) NOT NULL CHECK (base_price >= 0),
    price_per_kg  NUMERIC(10,2) NOT NULL CHECK (price_per_kg >= 0),
    delivery_days INTEGER       NOT NULL CHECK (delivery_days > 0)
);

-- 5. Почтовые отправления (связь с clients x2, post_offices x2, tariffs)
CREATE TABLE shipments (
    shipment_id      SERIAL PRIMARY KEY,
    tracking_number  VARCHAR(30)   NOT NULL UNIQUE,
    sender_id        INTEGER       NOT NULL REFERENCES clients(client_id) ON DELETE RESTRICT,
    recipient_id     INTEGER       NOT NULL REFERENCES clients(client_id) ON DELETE RESTRICT,
    origin_office_id INTEGER       NOT NULL REFERENCES post_offices(office_id) ON DELETE RESTRICT,
    dest_office_id   INTEGER       NOT NULL REFERENCES post_offices(office_id) ON DELETE RESTRICT,
    tariff_id        INTEGER       NOT NULL REFERENCES tariffs(tariff_id) ON DELETE RESTRICT,
    weight_kg        NUMERIC(6,2)  NOT NULL CHECK (weight_kg > 0),
    total_cost       NUMERIC(10,2) NOT NULL CHECK (total_cost > 0),
    status           VARCHAR(30)   NOT NULL CHECK (status IN ('принято', 'в пути', 'прибыло', 'доставлено')),
    created_at       TIMESTAMP     NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CHECK (sender_id <> recipient_id)
);

-- 6. События отслеживания маршрута (связь с shipments, post_offices, employees)
CREATE TABLE tracking_events (
    event_id     SERIAL PRIMARY KEY,
    shipment_id  INTEGER      NOT NULL REFERENCES shipments(shipment_id) ON DELETE CASCADE,
    office_id    INTEGER      NOT NULL REFERENCES post_offices(office_id) ON DELETE RESTRICT,
    employee_id  INTEGER      NOT NULL REFERENCES employees(employee_id) ON DELETE RESTRICT,
    event_status VARCHAR(40)  NOT NULL,
    event_time   TIMESTAMP    NOT NULL,
    comment      VARCHAR(150)
);

-- Индексы по внешним ключам и полям поиска
CREATE INDEX idx_employees_office       ON employees(office_id);
CREATE INDEX idx_shipments_sender       ON shipments(sender_id);
CREATE INDEX idx_shipments_dest_office  ON shipments(dest_office_id);
CREATE INDEX idx_shipments_status       ON shipments(status);
CREATE INDEX idx_tracking_shipment_time ON tracking_events(shipment_id, event_time);

-- Наполнение контрольными данными
INSERT INTO post_offices (postal_code, city, address, phone) VALUES
    ('630073', 'Новосибирск', 'пр-т Карла Маркса, 20', '+7(383)346-01-10'),
    ('630099', 'Новосибирск', 'ул. Советская, 33',     '+7(383)222-14-50'),
    ('101000', 'Москва',      'ул. Мясницкая, 26',     '+7(495)628-72-06'),
    ('190000', 'Санкт-Петербург', 'ул. Почтамтская, 9', '+7(812)312-83-05'),
    ('620000', 'Екатеринбург', 'пр-т Ленина, 39',      '+7(343)371-24-88'),
    ('660049', 'Красноярск',  'пр-т Мира, 102',        '+7(391)227-19-40');

INSERT INTO employees (office_id, full_name, position, hire_date) VALUES
    (1, 'Соколова Анна Игоревна',      'Оператор связи',     '2022-03-14'),
    (1, 'Морозов Дмитрий Павлович',    'Сортировщик',        '2023-06-01'),
    (2, 'Волкова Елена Сергеевна',     'Начальник отделения','2020-09-10'),
    (3, 'Кузнецов Алексей Викторович', 'Оператор связи',     '2021-11-22'),
    (4, 'Петрова Ольга Николаевна',    'Оператор связи',     '2024-02-05'),
    (5, 'Лебедев Иван Андреевич',      'Курьер-логист',      '2023-08-19'),
    (6, 'Новикова Мария Олеговна',     'Стажёр-оператор',    '2026-11-01');

INSERT INTO clients (full_name, phone, email, address) VALUES
    ('Иванов Сергей Петрович',     '+7(913)555-01-01', 'ivanov@mail.ru',   'Новосибирск, ул. Титова, 14'),
    ('Смирнова Дарья Алексеевна',  '+7(916)555-02-02', 'smirnova@ya.ru',   'Москва, ул. Тверская, 18'),
    ('Козлов Артём Владимирович',  '+7(921)555-03-03', 'kozlov@bk.ru',     'Санкт-Петербург, Невский пр-т, 45'),
    ('Орлова Татьяна Дмитриевна',  '+7(912)555-04-04', 'orlova@inbox.ru',  'Екатеринбург, ул. Малышева, 71'),
    ('Фёдоров Максим Юрьевич',     '+7(913)555-01-01', 'fedorov@mail.ru',  'Новосибирск, ул. Немировича-Данченко, 120'),
    ('Громова Ксения Евгеньевна',  '+7(905)555-06-06', 'gromova@ya.ru',    'Красноярск, ул. Ленина, 54'),
    ('Белов Никита Романович',     '+7(913)555-07-07', 'belov@list.ru',    'Новосибирск, Красный пр-т, 82');

INSERT INTO tariffs (name, max_weight_kg, base_price, price_per_kg, delivery_days) VALUES
    ('Стандарт',        10.00,  350.00, 120.00, 7),
    ('Первый класс',     5.00,  650.00, 210.00, 3),
    ('Экспресс EMS',    20.00, 1100.00, 320.00, 2),
    ('Тяжеловес',       50.00,  900.00, 150.00, 10);

INSERT INTO shipments (tracking_number, sender_id, recipient_id, origin_office_id, dest_office_id, tariff_id, weight_kg, total_cost, status, created_at) VALUES
    ('RU-2026-0001', 1, 2, 1, 3, 3,  2.50, 1900.00, 'доставлено', '2026-12-01 09:15:00'),
    ('RU-2026-0002', 1, 3, 1, 4, 2,  1.20,  902.00, 'в пути',     '2026-12-05 11:40:00'),
    ('RU-2026-0003', 2, 4, 3, 5, 1,  4.80,  926.00, 'прибыло',    '2026-12-06 14:20:00'),
    ('RU-2026-0004', 3, 1, 4, 1, 3,  5.00, 2700.00, 'прибыло',    '2026-12-08 10:05:00'),
    ('RU-2026-0005', 4, 2, 5, 3, 4, 18.00, 3600.00, 'в пути',     '2026-12-09 16:30:00'),
    ('RU-2026-0006', 5, 6, 2, 6, 1,  3.10,  722.00, 'принято',    '2026-12-10 08:50:00'),
    ('RU-2026-0007', 2, 1, 3, 2, 2,  0.80,  818.00, 'доставлено', '2026-12-10 12:10:00'),
    ('RU-2026-0008', 1, 4, 1, 5, 3,  3.50, 2220.00, 'в пути',     '2026-12-11 15:00:00');

INSERT INTO tracking_events (shipment_id, office_id, employee_id, event_status, event_time, comment) VALUES
    (1, 1, 1, 'Принято в отделении',     '2026-12-01 09:20:00', 'Оформлено без повреждений'),
    (1, 1, 2, 'Передано в сортировку',   '2026-12-01 18:00:00', 'Магистральный рейс на Москву'),
    (1, 3, 4, 'Прибыло в место вручения','2026-12-03 08:30:00', 'Готово к выдаче получателю'),
    (1, 3, 4, 'Вручено адресату',        '2026-12-03 14:12:00', 'Выдано по паспорту'),
    (2, 1, 1, 'Принято в отделении',     '2026-12-05 11:45:00', 'Упаковано в коробку M'),
    (2, 1, 2, 'Отправлено в путь',       '2026-12-05 20:10:00', 'Направление Санкт-Петербург'),
    (3, 3, 4, 'Принято в отделении',     '2026-12-06 14:25:00', 'Стандартное отправление'),
    (3, 5, 6, 'Прибыло в место вручения','2026-12-11 09:40:00', 'Ожидает получателя'),
    (4, 4, 5, 'Принято в отделении',     '2026-12-08 10:15:00', 'Экспресс-доставка EMS'),
    (4, 1, 1, 'Прибыло в место вручения','2026-12-10 11:00:00', 'Передано на выдачу в Новосибирске'),
    (5, 5, 6, 'Принято в отделении',     '2026-12-09 16:35:00', 'Крупногабаритный груз 18 кг'),
    (6, 2, 3, 'Принято в отделении',     '2026-12-10 08:55:00', 'Ожидает формирования партии'),
    (7, 3, 4, 'Принято в отделении',     '2026-12-10 12:15:00', 'Первый класс'),
    (7, 2, 3, 'Вручено адресату',        '2026-12-12 16:05:00', 'Вручено лично'),
    (8, 1, 1, 'Принято в отделении',     '2026-12-11 15:05:00', 'Экспресс-отправление в Екатеринбург');
