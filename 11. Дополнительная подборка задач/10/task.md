:type text
# Освобождение мьютекса не владеющей им нитью

Что будет выведено на экран? Если возможны несколько вариантов – привести все. Кратко обосновать ответ.

```c
pthread_mutex_t mt = PTHREAD_MUTEX_INITIALIZER;

void* fn(void * arg) {
    pthread_mutex_unlock(&mt);
    printf("%d\n", *(int*)arg);
    pthread_mutex_lock(&mt);
    return NULL;
}

int main() {
    int i = 0; pthread_t th_id;
    pthread_mutex_lock(&mt);
    pthread_create(&th_id, NULL, fn, &i);
    i++;
    pthread_create(&th_id, NULL, fn, &i);
    return 0;
}
```

В программах считается, что все системные вызовы отрабатывают успешно, подключение заголовочных файлов разрешено не указывать.

Источник: `Подборки задач.md`, 2024 год, задание №4.
