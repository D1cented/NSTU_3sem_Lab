# Команды
## Подготовка
`
createdb -U postgres postal_service
psql -U postgres -d postal_service -f schema_and_seed.sql
psql -U postgres -d postal_service -c "\dt"
psql -U postgres -d postal_service -c "\d shipments"
`
## Сборка
`
cmake -S . -B build
cmake --build build
`
## Запуск
`
./build/postal_app --all
./build/postal_app --query 7
./build/postal_app
`
## Демонстрация
`
./build/postal_app --query 1
./build/postal_app --query 2
./build/postal_app --query 4
./build/postal_app --query 8
./build/postal_app --query 7
./build/postal_app --query 11
./build/postal_app --query 10
./build/postal_app --query 9
./build/postal_app --all
`
## SQL и сброс
`
psql -U postgres -d postal_service -f queries.sql
psql -U postgres -d postal_service -f schema_and_seed.sql
psql -U postgres -d postal_service -c "SELECT status FROM shipments WHERE tracking_number = 'RU-2026-0004';"
`
