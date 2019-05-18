#ifndef ELEMENTCONTROL_H
#define ELEMENTCONTROL_H

#include <QPointF>
#include <QList>

class QGraphicsScene;
class QGraphicsRectItem;
class Svg;

class ControlElement
{
	enum struct Selection{
		Disabled = 0,
		Single,
		Double,
		Multiple
	};

public:
	enum struct Type
	{
		None = 0,
		Pool = 1,
		Crane = 2
	};

private:
	Type mType = Type::None;

	bool mIsHover = false;
	bool mIsSelected = false;
	bool mIsError = false;

	static QList<ControlElement*> mElements;
	static Selection mSelectionMode;

	void desideVisual();

	QGraphicsRectItem* mSelection = nullptr;
	QList<Svg*> mSvgs;

	QGraphicsScene* mScene = nullptr;

	unsigned int mIndex;

public:
	ControlElement(QGraphicsScene* scene, Type type, uint index);
	~ControlElement();

	Type type(){ return mType; }
    inline uint index(){ return mIndex; }
	bool isCrane(){ return mType == Type::Crane; }
	bool isPool(){ return mType == Type::Pool; }
	static void enableMultipleSelection(bool is = true);
	static void enableDoubleSelection(bool is = true);
	static uint selectedCount();

	void markSelected(bool is = true);
	void markError(bool is = true);
	void markHover(bool is);

	bool isSelected(){ return mIsSelected; }
	bool isError(){ return mIsSelected; }
	bool isHover(){ return mIsHover; }

	static void unmarkSelectedAll(Type t);
	static void unmarkErrorAll(Type t);
	static void unmarkHoverAll();
	void unmarkAll(Type t);

	bool isPointInside(const QPointF& pt);

	static ControlElement* onMouseMove(const QPointF& pt);
	static ControlElement* onMousePress(const QPointF& pt);

	bool hasSelectionRect(){ return mSelection != nullptr; }

protected:
	// each inherited class of Element control class
	// MUST add its members to mSvg list with addSvg()
	// and set its selection rectangle with setSelectionRect
	void addSvg(Svg* svg);
    void removeSvg(Svg* svg);
	void updateSelectionRect(const QRectF& r);
};

#endif // ELEMENTCONTROL_H
