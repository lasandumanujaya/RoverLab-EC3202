#pragma once

constexpr int Width = 5;
constexpr int Cells = Width * Width;
constexpr int MaxPath = Cells * Cells;
constexpr int QueueCapacity = 32;

inline bool validCell(int id) {
    return id >= 1 && id <= Cells;
}
