# ЛР10: місця відмови

Операція - причина відмови. Зараз: як відмова обробляється в гілці lab09-stl.

1. Library::findById(id), findByIdIndexed(id) - немає фільму із заданим кодом. Зараз: повертається end().
2. lab09: (*lib.findById("F-005"))->title() - результат пошуку розіменовується без перевірки. Зараз: ігнорується, для відсутнього коду невизначена поведінка.
3. Library::add(item) - код уже є в каталозі. Зараз: ігнорується, дублікат додається, індекс указує на перший.
4. Library::at(i), Catalog<T>::at(i), ActorList::at(i) - вихід за межі індексу. Зараз: std::out_of_range.
5. LibraryItem(id, title, year) - погана назва чи рік поза [1888, 2026]. Зараз: std::invalid_argument або std::out_of_range без значення поля.
6. Film(title, director, year, durationMin, id) - поганий режисер чи тривалість поза [1, 600]. Зараз: std::invalid_argument або std::out_of_range без значення поля.
7. DocSeries(id, title, year, episodes) - епізодів менше 1. Зараз: std::out_of_range.
8. Viewer(name, cardId) - порожнє ім'я чи від'ємний номер абонемента. Зараз: std::invalid_argument або std::out_of_range.
9. LibraryItem::setTitle, Film::setDirector, Film::setDuration - некоректне значення поля. Зараз: повертається false.
10. Film::addLicenses(n) - n <= 0. Зараз: повертається false.
11. Film::issueLicense(), returnLicense() - немає вільної чи виданої ліцензії. Зараз: повертається false.
12. operator>>(istream&, Film&) - порушений формат рядка, рядок не перетворюється на число. Зараз: failbit у потоці, причина губиться.
13. lab05: std::ifstream in("catalog.txt") - файл не відкрився. Зараз: ігнорується, цикл читання нічого не читає.
14. Library::longestViewing() - порожній каталог. Зараз: повертається nullptr.
