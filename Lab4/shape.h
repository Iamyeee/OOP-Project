#pragma once
#include <windows.h>

class Shape
{
protected:
    long xs1 = 0;
    long ys1 = 0;
    long xs2 = 0;
    long ys2 = 0;
    bool isRubber = false;

public:
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2)
    {
        xs1 = x1;
        ys1 = y1;
        xs2 = x2;
        ys2 = y2;
    }

    void SetRubber(bool rubber)
    {
        isRubber = rubber;
    }

    bool IsRubber() const
    {
        return isRubber;
    }

    virtual Shape* CloneEmpty() const = 0;
    virtual const wchar_t* GetName() const = 0;
    virtual void Show(HDC hdc) = 0;
};

class PointShape : virtual public Shape
{
public:
    Shape* CloneEmpty() const override { return new PointShape(); }
    const wchar_t* GetName() const override { return L"\u041a\u0440\u0430\u043f\u043a\u0430"; }
    void Show(HDC hdc) override;
};

class LineShape : virtual public Shape
{
public:
    Shape* CloneEmpty() const override { return new LineShape(); }
    const wchar_t* GetName() const override { return L"\u041b\u0456\u043d\u0456\u044f"; }
    void Show(HDC hdc) override;
};

class RectShape : virtual public Shape
{
public:
    Shape* CloneEmpty() const override { return new RectShape(); }
    const wchar_t* GetName() const override { return L"\u041f\u0440\u044f\u043c\u043e\u043a\u0443\u0442\u043d\u0438\u043a"; }
    void Show(HDC hdc) override;
};

class EllipseShape : virtual public Shape
{
public:
    Shape* CloneEmpty() const override { return new EllipseShape(); }
    const wchar_t* GetName() const override { return L"\u0415\u043b\u0456\u043f\u0441"; }
    void Show(HDC hdc) override;
};
