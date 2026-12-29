
#include "mcigraph.hpp"
#include <cmath>
#include "raylib.h"

// soll Feder zwischen zwei Massenpunkten zeichen
void draw_spring(int x1, int y1, int x2, int y2,
                 int r = 70, int g = 70, int b = 70) {

    double dx = x2 - x1;
    double dy = y2 - y1;
    double length = std::sqrt(dx * dx + dy * dy);

    if (length == 0.0) {
        return;
    }

    // Richtung der Feder
    double ux = dx / length;
    double uy = dy / length;

    // Richtung senkrecht zur Feder
    double nx = -uy;
    double ny = ux;

    const int segments = 8;
    const double amplitude = 12.0;
    const double margin = 12.0;

    double prev_x = x1;
    double prev_y = y1;

    for (int i = 0; i <= segments; i++) {

        double distance = margin +
            (length - 2 * margin) * i / segments;

        double offset = 0.0;

        if (i > 0 && i < segments) {
            offset = (i % 2 == 0) ? amplitude : -amplitude;
        }

        double x = x1 + ux * distance + nx * offset;
        double y = y1 + uy * distance + ny * offset;

        draw_line(
            static_cast<int>(prev_x),
            static_cast<int>(prev_y),
            static_cast<int>(x),
            static_cast<int>(y),
            r, g, b
        );

        prev_x = x;
        prev_y = y;
    }

    draw_line(
        static_cast<int>(prev_x),
        static_cast<int>(prev_y),
        x2, y2,
        r, g, b
    );
}


 // zeichnet Festlager
void draw_fixed_support(int x, int y) {

    // Dreieck unter dem Massenpunkt
    draw_line(x, y + 10, x - 16, y + 35, 40, 100, 200);
    draw_line(x, y + 10, x + 16, y + 35, 40, 100, 200);
    draw_line(x - 16, y + 35, x + 16, y + 35, 40, 100, 200);

    // Linie als Untergrund
    draw_line(x - 22, y + 39, x + 22, y + 39, 40, 100, 200);
}

// Loslager
void draw_roller_support(int x, int y) {

    // Dreieck
    draw_line(x, y + 10, x - 16, y + 30, 40, 100, 200);
    draw_line(x, y + 10, x + 16, y + 30, 40, 100, 200);
    draw_line(x - 16, y + 30, x + 16, y + 30, 40, 100, 200);

    // Zwei Rollen
    draw_circle(x - 9, y + 36, 4, false, 40, 100, 200);
    draw_circle(x + 9, y + 36, 4, false, 40, 100, 200);

    // Untergrund
    draw_line(x - 22, y + 43, x + 22, y + 43, 40, 100, 200);
}

// Kraftpfeil, dieser soll in Richtung der Kraft zeigen
void draw_force(int x, int y, int fx, int fy) {

    double length = std::sqrt(fx * fx + fy * fy);

    if (length == 0.0) {
        return;
    }

    // Normierter Richtungsvektor
    double ux = fx / length;
    double uy = fy / length;

    // Länge des Pfeils
    const int arrow_length = 65;

    int start_x = x - static_cast<int>(ux * arrow_length);
    int start_y = y - static_cast<int>(uy * arrow_length);

    // Schaft des Pfeils
    DrawLineEx(
        {(float)start_x, (float)start_y},
        {(float)x, (float)y},
        5.0f,
        RED
    );

    // Pfeilspitze 
    double nx = -uy;
    double ny = ux;

    int tip_x = x - static_cast<int>(ux * 14);
    int tip_y = y - static_cast<int>(uy * 14);

    // linke Spitze
    DrawLineEx(
        {(float)x, (float)y},
        {(float)(tip_x + nx * 7), (float)(tip_y + ny * 7)},
        5.0f,
        RED
    );

    // rechte Spitze
    DrawLineEx(
        {(float)x, (float)y},
        {(float)(tip_x - nx * 7), (float)(tip_y - ny * 7)},
        5.0f,
        RED
    );
}


int main() {

    // Teststruktur
    const int spalten = 6;
    const int zeilen = 4;
    const int abstand = 90;
    const int start_x = 200;
    const int start_y = 170;

    while (running()) {

        begin_drawing();

        draw_text(
            "Topologieoptimierung - GUI-Test",
            40, 35, 30,
            60, 60, 60
        );

        // Horizontale und vertikale Federn
        for (int z = 0; z < zeilen; z++) {
            for (int s = 0; s < spalten; s++) {

                int x = start_x + s * abstand;
                int y = start_y + z * abstand;

                if (s + 1 < spalten) {
                    draw_spring(x, y, x + abstand, y);
                }

                if (z + 1 < zeilen) {
                    draw_spring(x, y, x, y + abstand);
                }
            }
        }

        // Diagonale Federn
        for (int z = 0; z < zeilen - 1; z++) {
            for (int s = 0; s < spalten - 1; s++) {

                int x = start_x + s * abstand;
                int y = start_y + z * abstand;

                // Links oben nach rechts unten
                draw_spring(
                    x, y,
                    x + abstand, y + abstand,
                    60, 60, 60
                );

                // Rechts oben nach links unten
                draw_spring(
                    x + abstand, y,
                    x, y + abstand,
                    180, 180, 180
                );
            }
        }

        // Massenpunkte zuletzt zeichnen
        for (int z = 0; z < zeilen; z++) {
            for (int s = 0; s < spalten; s++) {

                int x = start_x + s * abstand;
                int y = start_y + z * abstand;

                draw_circle(
                    x, y, 10, false,
                    110, 110, 110
                );
            }
        }

        // Festlager links unten
    draw_fixed_support(
        start_x,
        start_y + (zeilen - 1) * abstand
    );

        // Loslager rechts unten
    draw_roller_support(
        start_x + (spalten - 1) * abstand,
        start_y + (zeilen - 1) * abstand
    );

        // Vertikale Kraft nach unten
    draw_force(
        start_x + 2 * abstand,
        start_y,
        0, 100
    );

        end_drawing();
    }

    return 0;
}
