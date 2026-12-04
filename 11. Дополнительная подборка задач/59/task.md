:type function
# Свободные области длиннее предыдущих занятых (вариант 1)

В ФС используются битовые массивы для хранения информации о свободных и занятых блоках. Область блоков содержит N блоков. Написать функцию, принимающую в качестве параметров указатель на область памяти, в которой находится битовый массив и размер в блоках области блоков файловой системы, которая находит и выводит на стандартное устройство вывода количество непрерывных областей свободных блоков файловой системы, каждая из которых имеет размер, больший размера предшествующей области памяти занятых блоков. Считать, что начальные блоки области заняты.

Первая строка `*.in` — число блоков `N`, вторая — `N` битов в порядке блоков (неупакованная запись; при вызове их нужно упаковать в битовый массив). `1` означает свободный блок, `0` — занятый. В `*.out` — одно выведенное число.


---

# Подсказка

Количество областей свободных блоков

```c
#include <stdio.h>
#include <limits.h>

/*   в freebits свободные блоки помечены '1', занятые '0' */

void print_count(const unsigned *freebits, int nblk)
{
    const unsigned ELEM_BIT = sizeof(*freebits) * CHAR_BIT;
    int i;
    int prev = -1;
    int prevind = -1;
    int sizebusy = -1;
    int goodcount = 0;
    for (i = 0; i < nblk; ++i) {
        if (freebits[i / ELEM_BIT] & (1U << i % ELEM_BIT)) {

             // free block
             if (prev != 1) {
                  // state change
                  if (prevind >= 0) {
                      sizebusy = i - prevind;
                  }
                  prev = 1;
                  prevind = i;
             }
         } else {
             // busy block
             if (prev != 0) {
                  // state change
                  if (prevind >= 0) {
                      if (i - prevind > sizebusy)
                          ++goodcount;
                  }
                  prev = 0;
                  prevind = i;
             }
         }
     }
     if (prev == 1) {
         // state change
         if (prevind >= 0) {
             if (i - prevind > sizebusy)
                 ++goodcount;
         }
     }
     printf("%d\n", goodcount);
}
```
