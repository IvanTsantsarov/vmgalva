#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QPen>


#include "controlelement.h"
#include "svg.h"

#define COLOR_SELECT QColor(219, 166, 52, 150)
#define COLOR_SELECT_HOVER QColor(219, 166, 52, 150)

#define COLOR_ERROR QColor(158, 49, 49, 150)
#define COLOR_ERROR_HOVER QColor(158, 49, 49, 250)

#define COLOR_HOVER QColor(72, 92, 124, 30)


#define SELECTION_WIDTH 50

ControlElement::Selection ControlElement::mSelectionMode = ControlElement::Selection::Single;
QList<ControlElement*> ControlElement::mElements;

ControlElement::ControlElement(QGraphicsScene* scene, Type type, uint index)
{
	mType = type;
	mScene = scene;
	mIndex = index;
	mElements.append(this);
}

ControlElement::~ControlElement()
{
	mElements.removeOne(this);
	if( mSelection )
		 delete mSelection;

}

void ControlElement::enableMultipleSelection(bool is)
{
	ControlElement::mSelectionMode = is ? Selection::Multiple : Selection::Single;
}

void ControlElement::enableDoubleSelection(bool is)
{
	ControlElement::mSelectionMode = is ? Selection::Double : Selection::Single;
}

uint ControlElement::selectedCount()
{
	uint count = 0;

	foreach(ControlElement* e, ControlElement::mElements)
		count += e->mIsSelected ? 1 : 0;

	return count;
}

void ControlElement::desideVisual()
{
	if( !mSelection )
		return;

	if( mIsHover )
	{
		if( mIsSelected )
			mSelection->setPen(QPen(COLOR_SELECT_HOVER,SELECTION_WIDTH));

		if( mIsError)
			mSelection->setBrush(COLOR_ERROR_HOVER);

		if( !mIsSelected && !mIsError)
			mSelection->setPen(QPen(COLOR_HOVER,SELECTION_WIDTH));
	}else
	{
		if( mIsSelected )
			mSelection->setPen(QPen(COLOR_SELECT,SELECTION_WIDTH));
		else
			mSelection->setPen(Qt::NoPen);

		if( mIsError)
			mSelection->setBrush(COLOR_ERROR);
		else
			mSelection->setBrush(Qt::NoBrush);
	}
}

void ControlElement::markSelected(bool is)
{
	if( is )
	{
		ControlElement::unmarkAll(type());
		mIsSelected = is;
	}

	desideVisual();
}

void ControlElement::markError(bool is)
{
	mIsError = is;
	desideVisual();
}

void ControlElement::markHover(bool is)
{
	unmarkHoverAll();
	mIsHover = is;
	desideVisual();
}

void ControlElement::unmarkSelectedAll(Type t)
{
	foreach(ControlElement* e, ControlElement::mElements)
	{
		if( e->type() != t )
			continue;

		e->mIsSelected = false;
		e->desideVisual();
	}
}

void ControlElement::unmarkErrorAll(Type t)
{
	foreach(ControlElement* e, ControlElement::mElements)
	{
		if( e->type() != t )
			continue;

		e->mIsError = false;
		e->desideVisual();
	}
}

void ControlElement::unmarkHoverAll()
{
	foreach(ControlElement* e, ControlElement::mElements)
	{
		e->mIsHover = false;
		e->desideVisual();
	}
}

void ControlElement::unmarkAll(Type t)
{
	unmarkSelectedAll(t);
	unmarkErrorAll(t);
	unmarkHoverAll();
}

bool ControlElement::isPointInside(const QPointF& pt)
{
	foreach(Svg* svg, mSvgs)
	{
		if(svg->isInside(pt))
			return true;
	}

    return false;
}

void ControlElement::addSvg(Svg* svg)
{
    mSvgs.append(svg);
}

void ControlElement::removeSvg(Svg *svg)
{
    mSvgs.removeOne(svg);
}


void ControlElement::updateSelectionRect(const QRectF& r)
{
	Q_ASSERT(mScene);
	if( !mSelection )
	{
		mSelection = mScene->addRect( r );
		mSelection->setPen(Qt::NoPen);
		mSelection->setBrush(Qt::NoBrush);
	}
	else
		mSelection->setRect(r);
}



ControlElement* ControlElement::onMouseMove(const QPointF& pt)
{
	ControlElement::unmarkHoverAll();

	foreach(ControlElement* e, ControlElement::mElements)
	{
		if( e->isPointInside(pt) )
		{
			e->markHover(true);
			return e;
		}
	}

	return nullptr;
}

ControlElement* ControlElement::onMousePress(const QPointF& pt)
{
    ControlElement* prev = nullptr;
	foreach(ControlElement* e, ControlElement::mElements)
	{
		if( e->isPointInside(pt) )
		{
            if( e->type() == Type::Crane )
                prev = e;
            else
            if( e->type() == Type::Pool )
                return e;
		}
	}

    return prev;
}
