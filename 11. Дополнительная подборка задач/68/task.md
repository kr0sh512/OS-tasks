:type text
# Выбор сообщений разного типа из очереди System V

Что будет выведено на экран в результате работы фрагмента программы? Если возможны несколько вариантов – привести все. Предполагается, что обращение к функции вывода на экран прорабатывает атомарно и без буферизации. Все системные вызовы прорабатывают успешно. Подключение заголовочных файлов опущено. msgId – идентификатор существующей пустой очереди сообщений.

```c
struct
{
   long type;
   char data[1];
} msg;
……..
msg.type = 1; msg.data[0] = 'a'; msgsnd(msgId, &msg, 1, 0);
msg.type = 2; msg.data[0] = 'b'; msgsnd(msgId, &msg, 1, 0);
msg.type = 2; msg.data[0] = 'c'; msgsnd(msgId, &msg, 1, 0);
msg.type = 1; msg.data[0] = 'd'; msgsnd(msgId, &msg, 1, 0);
msgrcv(msgId, &msg, 1, 2, 0); putchar(msg.data[0]);
msgrcv(msgId, &msg, 1, 0, 0); putchar(msg.data[0]);
msgrcv(msgId, &msg, 1, 1, 0); putchar(msg.data[0]);
……
```

Источник: `Подборки задач.md`, 2016 год, задание №7 (сборник).
