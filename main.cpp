#include "Graph.h"
#include "Simple_window.h"
#include <cmath>
#include <iostream>

using namespace Graph_lib;

// Рекурсивная функция построения дерева Пифагора
void pythagoras_tree(
    Point p,             // левый нижний угол квадрата
    double size,         // длина стороны
    double angle,        // угол поворота (радианы)
    int depth,           // глубина рекурсии
    Vector_ref<Shape>& shapes
)
{
    if (depth == 0) return;

    double dx = size * std::cos(angle);
    double dy = size * std::sin(angle);

    double px = -size * std::sin(angle);
    double py =  size * std::cos(angle);

    Point p1 = p;
    Point p2(p.x + dx,     p.y - dy);
    Point p3(p2.x + px,    p2.y - py);
    Point p4(p.x + px,     p.y - py);

    Polygon* square = new Polygon;
    square->add(p1);
    square->add(p2);
    square->add(p3);
    square->add(p4);
    square->set_color(Color::dark_green);
    square->set_fill_color(Color::green);

    shapes.push_back(square);

    Point left_base  = p4;
    Point right_base = p3;

    double new_size = size * 0.7;

    pythagoras_tree(left_base,  new_size, angle + M_PI / 4, depth - 1, shapes);
    pythagoras_tree(right_base, new_size, angle - M_PI / 4, depth - 1, shapes);
}

int main()

{
    const int win_w = 800;
    const int win_h = 600;

    Simple_window win(Point(100, 100), win_w, win_h, "Pythagoras Tree");

    Vector_ref<Shape> shapes;

    Point start(350, 500);
    double size = 100.0;

    int max_depth = 14;
    int depth = 1;


    Text depth_text(Point(20, 30), "Depth: 1");
    depth_text.set_color(Color::blue);
    win.attach(depth_text);

    for (;;)
    {

        for (int i = 0; i < shapes.size(); ++i)
            win.detach(shapes[i]);
        shapes.clear();

        pythagoras_tree(start, size, 0.0, depth, shapes);

        for (int i = 0; i < shapes.size(); ++i)
            win.attach(shapes[i]);

        depth_text.set_label("Depth: " + std::to_string(depth));

        win.wait_for_button();

        if (depth >= max_depth)
            break;

        ++depth;
    }

    return 0;
}


