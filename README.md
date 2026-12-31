1 задание 

1.1 virtual int Value() const = 0

virtual - метод виртуальный, то есть можно переопределить в наследнике 

int - возвращет целое число 

const - не изменяет обычные поля объектов 

= 0 - чисто виртуальный метод 

1.2 при public-наследовании уровни доступа сохраняются, то есть мы не можем  работать с приватными полями родителя; public - модификатор доступа, который позволяет обращаться к полям и методам извне; наследование по умолчанию у class - private; public-наследование не открывает private-поля базы.

1.3 наследник не обязан реализовывать все виртуальные методы. создать объект можно, если у него нет неопределенных чисто виртуальных методов. 

1.4 собстенный деструктор наследнику не нужен, так как int не требует ручного освобождения ресурсов, компилятор автоматически сгенерирует деструктор наследника. виртуальный деструктор базы обеспечивает обеспечивает уничтожение объекта наследника через указатель на базовый класс.

пример А
```cpp
class Shape {
public:
virtual int Area() const = 0;
virtual ~Shape() = default;
}; 
class Square : public Shape {
public:
int Area() const override { return 25; } // без const программа не скомпилируется, переопределения не произойдет, так как в базовом методе есть const, а в наследнике нет.
};
int main() { Square square; }
```
пример Б
```cpp
#include <iostream>
class Counter {
private:
int value_ = 0;
public:
void Set(int value) { value_ = value; } // нужно заменить value на value_, чтобы обратиться к приватному полю и заменить 0 на 9.
int Get() const { return value_; }
};
int main() {
Counter counter;
counter.Set(9);
std::cout << counter.Get() << '\n';
}
```
В примере Б Set(9) должен изменить значение поля, которое возвращает Get()

2 задание 

```cpp
#include <iostream>
#include <string>
class Pass {
protected:
int base_;
public:
explicit Pass(int base) : base_(base) {
std::cout << "Pass+\n";
}
std::string Name() const { return "pass"; }
virtual int Price(int hours) const { return base_ * hours; }
virtual ~Pass() { std::cout << "Pass-\n"; }
};
class WeekendPass : public Pass {
private:
int extra_;
public:
WeekendPass(int base, int extra) : Pass(base), extra_(extra) {
std::cout << "Weekend+\n";
}
std::string Name() const { return "weekend"; }
int Price(int hours) const override {
return base_ * hours + extra_;
}
~WeekendPass() override { std::cout << "Weekend-\n"; }
};
void Print(const Pass& pass, int hours) {
std::cout << pass.Name() << ' ' << pass.Price(hours) << '\n';
}
void Copy(Pass pass) { // здесь нет &, поэтому объект передается по значению, создается копия родительской части pass, а поле extra_ теряется, и мы считаем price по формуле  base_ * hours
std::cout << "copy " << pass.Price(2) << '\n';
}
int main() {
WeekendPass pass(5, 3); // base_= 5, extra = 3
Print(pass, 2); // hours = 2
std::cout << pass.Name() << ' ' << pass.Price(1) << '\n'; // pass 13 (строчка 75) weekend 8 (hours = 1)
Copy(pass);
std::cout << "end\n"; // copy 10 (10 потому что (строчка 82))
```
вывод: 
Pass+ (вызов конструктора родителя )
Weekend+ (вызов конструктора наследника)
pass 13 
weekend 8 
copy 10 
Pass- (уничтожается копия объекта pass)
end (строчка 90)
Weekend- (деструктор наследника, в обратном порядке)
Pass- (вызов деструктора родителя)

Ответы на вопросы: 
1. Name() не виртуальный метод, поэтому реализация выбирается по статическому типу.
В функции Print() это Pass, а в main - WeekendPass
2. копия родителя Pass
3. Pass+ выводится, когда создаем объект из числа int, а тут мы создаем объект ИЗ ОБЪЕКТА, а не из числа. 
4. после вызова функции Copy() удаляется копия объекта и выводится Pass-, а потом уже выводится end.

задание 3
вывод:
Проверка № 1
[app] Hello
[app] Bye
[app] Again
3
Проверка № 2
2
2
Hello
Bye
Проверка № 3
0
2
Hello
Bye
Проверка № 4
0
1
Проверка № 5
0
0
Проверка № 6
0
0
1
New
Проверка № 7
0
1
1
New
Hello

Ответы на вопросы:
1. виртуальный вызов находится в функции SendBatch(), в строке channel.Send(message), в зависимости от фактического типа объекта вызывается метод Send() класса ConsoleChannel или HistoryChannel.
2. SendBatch() принимает ссылку на базовый класс MessageChannel, чтобы работать с обоими наследниками, а не только с HistoryChannel. благодаря виртуальному методу Send() вызывается нужная реализация.
3. потому что в базовом классе деструктор виртуальный, а поля наследников не требуют ручного освобождения памяти, поэтому компилятор автоматически создаёт деструкторы наследников.


