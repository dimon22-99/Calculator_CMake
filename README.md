# Calculator_CMake
Собственная реализация программы "Калькулятор" из глав 6, 7 книги Б. Страуструпа "Программирование: принципы и практика использования C++" под Ubuntu.

# Инсрукция:
# 1. Открытие проекта в QT Creator

   1.1 Запускаем QT Creator под Ubuntu
   
   1.2 Выбираем пункт меню File - Oper Open File Or Project
   
   1.3 Переходим в папку проекта

   1.4 Выбираем тип файла CMake Project File:
   <img width="1159" height="750" alt="image" src="https://github.com/user-attachments/assets/7728d212-9bdb-4d9e-a721-6b572a222883" />

   1.5 Выбираем файл Calcu;ator_CMake.txt, нажимаем Open

   1.6 Далее нужно настроить пути сборки. Нужно оставить пути по умолчанию:
   <img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/6ebbb49a-b9d4-4f04-9727-b8b1c0fc30ea" />

   Нажать кнопку "Configure Project". В папку проекта добавится папка build и файл CMakeLists.txt.user:
   <img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/8b83c265-a469-4481-8d9f-bd92f4f8d5c7" />

   При коммите в репозиторий GIT будет их игнорировать.


# 2. Запуск программы
   2.1 Открываем терминал Linux

   2.2 Вводим путь к программе:
   /Calculator_CMake/build/Desktop-Debug/Calculator_CMake

   2.3 Нажимаем Enter.
# 3. Использование
Символ ">" - это приглашение ко вводу. Допускаются следующие операции: +, -, *, /, (, ), {, }, ! (факториал),

 '#' (объявление переменной),
 
 = (присваивание значение переменной),
 
 функции sqrt(x) (вычисление квадратного корня), pow(a, b) - вычисление степени b (должно быть целым числом) числа a,
 
 ; (конец ввода текущей операции), exit; (выход из программы).

 Например:
 <img width="1400" height="191" alt="image" src="https://github.com/user-attachments/assets/cc90eeed-bdac-4b78-a1b0-2fef2cd9b277" />
