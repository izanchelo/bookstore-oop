# «Книжковий магазин» (Варіант 8)

навчальний проєкт з ООП (C++).

## збірка та запуск тестів
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure