#ifndef input_H
#define input_H

typedef enum {
    Start,
    Pause,
    Terminate,
    Left,
    Right,
    Up,
    Down,
    Action
} UserAction_t;


UserAction_t handleInput(int key); 

#endif // input_H