class Screen { public: int data[765]; virtual void a(); virtual void b(); virtual void draw(); };
void call_draw(Screen *s) { s->draw(); }
