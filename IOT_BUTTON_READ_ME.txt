После добавления компонента button из iot_solution в каталог managed_components загружаются добавляемые компоненты.
В заголовочном файле <Путь до проекта>/managed_components/espressif__button/include/iot_button.h есть описание перечисления (от англ. enumeration) button_event_t
typedef enum {
    BUTTON_PRESS_DOWN = 0,
    BUTTON_PRESS_UP,
    BUTTON_PRESS_REPEAT,
    BUTTON_PRESS_REPEAT_DONE,
    BUTTON_SINGLE_CLICK,
    BUTTON_DOUBLE_CLICK,
    BUTTON_MULTIPLE_CLICK,
    BUTTON_LONG_PRESS_START,
    BUTTON_LONG_PRESS_HOLD,
    BUTTON_LONG_PRESS_UP,
    BUTTON_PRESS_END,
    BUTTON_EVENT_MAX,
    BUTTON_NONE_PRESS,
} button_event_t;
Это список именованных целых чисел.
Компилятор просто подставляет числа:
    BUTTON_PRESS_DOWN — это на самом деле 0.
    BUTTON_PRESS_UP — это 1.
    Каждое следующее слово автоматически на 1 больше предыдущего.

Событий (можно использовать через iot_button_register_cb) из библиотеки esp-iot-solution, которые возникают при работе с кнопкой:
    BUTTON_PRESS_DOWN           Кнопка физически нажата (замыкание контакта). Срабатывает мгновенно.
    BUTTON_PRESS_UP             Кнопка отпущена (размыкание контакта).
    BUTTON_PRESS_REPEAT         Срабатывает при быстром повторяющемся нажатии (до того, как определится конечное число кликов).
    BUTTON_PRESS_REPEAT_DONE    Серия повторных нажатий завершена.
    BUTTON_SINGLE_CLICK         Одиночный короткий клик. Подтверждается после небольшой задержки, чтобы исключить вероятность двойного клика.
    BUTTON_DOUBLE_CLICK         Двойной клик.
    BUTTON_MULTIPLE_CLICK       Многократный клик (три и более). Количество нажатий обычно можно получить через доп. функции.
    BUTTON_LONG_PRESS_START     Кнопка удерживается нажатой дольше заданного порога «длинного нажатия» (обычно >500мс). Срабатывает один раз в момент достижения порога.
    BUTTON_LONG_PRESS_HOLD      Циклическое событие. Срабатывает постоянно, пока кнопка продолжает удерживаться после LONG_PRESS_START. Используется для плавной регулировки яркости или громкости.
    BUTTON_LONG_PRESS_UP        Кнопка отпущена после длинного нажатия.
    BUTTON_PRESS_END            Финальное событие любого взаимодействия. Означает, что «сессия» работы с кнопкой закончена.
    BUTTON_EVENT_MAX            Техническая константа для определения количества доступных событий.
    BUTTON_NONE_PRESS           Состояние покоя (события нет).

Событие BUTTON_PRESS_END означает полное завершение цикла обработки текущего взаимодействия с кнопкой. Под «сессией» здесь понимается весь процесс от первого нажатия до того момента, когда библиотека убедилась, что больше никаких связанных действий (например, дополнительных кликов в серии) не последует.
Завершение логики ожидания: Библиотека iot_button использует таймеры для распознавания двойных или многократных кликов. Пока время ожидания следующего клика не истекло, «сессия» считается открытой.
Финальный аккорд: BUTTON_PRESS_END срабатывает после всех остальных событий (SINGLE_CLICK, DOUBLE_CLICK, LONG_PRESS_UP и т.д.).
BUTTON_PRESS_END — это универсальное событие «закрытия» любого сценария. Оно срабатывает всегда, независимо от того, что именно вы сделали с кнопкой.
При одиночном клике:
    PRESS_DOWN → PRESS_UP → SINGLE_CLICK → PRESS_END (срабатывает, когда вышло время ожидания второго клика).
При длинном нажатии:
    RESS_DOWN → LONG_PRESS_START → LONG_PRESS_UP → PRESS_END.
Для тройного нажатия (и более):
    PRESS_DOWN → PRESS_UP → PRESS_DOWN → PRESS_UP → ... → MULTIPLE_CLICK → BUTTON_PRESS_END
    Важный нюанс: События SINGLE_CLICK или DOUBLE_CLICK при этом не сработают, так как библиотека ждет окончания интервала (таймаута), чтобы определить точное количество нажатий и выдать только один итоговый результат (MULTIPLE).
При двойном клике:
    PRESS_DOWN → PRESS_UP → PRESS_DOWN → PRESS_UP → DOUBLE_CLICK → PRESS_END.

Пример регистрации события:
    iot_button_register_cb(btn_handle, BUTTON_DOUBLE_CLICK, NULL, button_double_click_cb, NULL);

Как

