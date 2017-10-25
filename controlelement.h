#ifndef ELEMENTCONTROL_H
#define ELEMENTCONTROL_H

#include <QPointF>
#include <QList>

class QGraphicsScene;
class QGraphicsRectItem;
class Svg;

class ControlElement
{
	enum SelectionMode{
		Disabled = 0,
		Single,
		Double,
		Multiple
	};


	bool mIsHover = false;
	bool mIsSelected = false;
	bool mIsError = false;

	static QList<ControlElement*> mElements;
	static SelectionMode mSelectionMode;

	void desideVisual();

	QGraphicsRectItem* mSelection = nullptr;
	QList<Svg*> mSvgs;

	QGraphicsScene* mScene = nullptr;

public:
	ControlElement(QGraphicsScene* scene);
	~ControlElement();

	static void enableMultipleSelection(bool is = true);
	static void enableDoubleSelection(bool is = true);
	static uint selectedCount();

	void markSelected(bool is = true);
	void markError(bool is = true);
	void markHover(bool is);

	bool isSelected(){ return mIsSelected; }
	bool isError(){ return mIsSelected; }
	bool isHover(){ return mIsHover; }

	static void unmarkSelectedAll();
	static void unmarkErrorAll();
	static void unmarkHoverAll();
	void unmarkAll();

	bool isPointInside(const QPointF& pt);

	static void onMouseMove(const QPointF& pt);
	static void onMousePress(const QPointF& pt);

protected:
	// each inherited class of Element control class
	// MUST add its members to mSvg list with addSvg()
	// and set its selection rectangle with setSelectionRect
	void addSvg(Svg* svg);
	void addSelectionRect(const QRectF& r);
	void updateSelectionRect(const QRectF& r);
};

#endif // ELEMENTCONTROL_H
