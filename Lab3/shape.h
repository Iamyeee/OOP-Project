#pragma once
#include <windows.h>

class Shape
{
protected:
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;

public:
    virtual ~Shape() = default;

    void SetStart(int x, int y)
    {
        x1 = x2 = x;
        y1 = y2 = y;
    }

    void SetEnd(int x, int y)
    {
        x2 = x;
        y2 = y;
    }

    int GetX1() const { return x1; }
    int GetY1() const { return y1; }
    int GetX2() const { return x2; }
    int GetY2() const { return y2; }

    virtual void Draw(HDC hdc) const = 0;
    virtual void DrawRubberBand(HDC hdc) const = 0;
    virtual Shape* Clone() const = 0;
};

class PointShape : public Shape
{
public:
    void Draw(HDC hdc) const override;
    void DrawRubberBand(HDC hdc) const override;
    Shape* Clone() const override { return new PointShape(*this); }
};

class LineShape : public Shape
{
public:
    void Draw(HDC hdc) const override;
    void DrawRubberBand(HDC hdc) const override;
    Shape* Clone() const override { return new LineShape(*this); }
};

class RectShape : public Shape
{
public:
    void Draw(HDC hdc) const override;
    void DrawRubberBand(HDC hdc) const override;
    Shape* Clone() const override { return new RectShape(*this); }
};

class EllipseShape : public Shape
{
public:
    void Draw(HDC hdc) const override;
    void DrawRubberBand(HDC hdc) const override;
    Shape* Clone() const override { return new EllipseShape(*this); }
};