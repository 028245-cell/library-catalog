# ЛР9: вибір контейнерів

1. Library::items_ - std::vector<std::unique_ptr<LibraryItem>>.
   Операції: додавання в кінець - амортизоване O(1); прохід алгоритмом (find_if, copy_if, accumulate) - O(n); доступ за позицією - O(1).
   std::list дав би O(1) вставку в середину, яка тут не потрібна, зате прохід ним повільніший, а std::sort до нього не застосовний.

2. Library::index_ - std::map<std::string, std::size_t> (id -> позиція у векторі).
   Операції: пошук find(id) - O(log n); вставка під час add - O(log n); перебудова після списання - O(n log n).
   Лінійний find_if по вектору дає O(n) на кожен запит, а std::unordered_map не тримає id упорядкованими й потребує хеш-функції.

3. Результат groupByDirector() - std::map<std::string, std::vector<const Film*>>.
   Операції: додавання в групу - O(log k); обхід груп - O(k), уже за алфавітом; пошук групи - O(log k), де k - кількість режисерів.
   std::unordered_map видав би режисерів у довільному порядку, і для друку довелося б окремо сортувати ключі.

4. Результати sorted() і select() - std::vector<const LibraryItem*>.
   Операції: push_back через back_inserter - амортизоване O(1); std::sort і std::stable_sort - O(n log n); прохід - O(n).
   std::list не дає ітераторів довільного доступу для std::sort, а копії самих об'єктів неможливі, бо LibraryItem абстрактний.
