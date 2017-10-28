#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QPen>


#include "controlelement.h"
#include "svg.h"

#define COLOR_SELECT QColor(219, 166, 52, 50)
#define COLOR_SELECT_HOVER QColor(219, 166, 52, 80)

#define COLOR_ERROR QColor(158, 49, 49, 50)
#define COLOR_ERROR_HOVER QColor(158, 49, 49, 80)

#define COLOR_HOVER QColor(72, 92, 124, 30)


#define SELECTION_WIDTH 5

ControlElement::SelectionMode ControlElement::mSelectionMode = ControlElement::Single;
QList<ControlElement*> ControlElement::mElements;

ControlElement::ControlElement(QGraphicsScene* scene, Type type)
{
	mType = type;
	mScene = scene;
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
	ControlElement::mSelectionMode = is ? Multiple : Single;
}

void ControlElement::enableDoubleSelection(bool is)
{
	ControlElement::mSelectionMode = is ? Double : Single;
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
		switch(ControlElement::mSelectionMode)
		{
			case Disabled: mIsSelected = false;
			case Single: ControlElement::unmarkAll(); mIsSelected = is; break;
			case Double:
				if( ControlElement::selectedCount() > 2 )
					mIsSelected = false;
			break;
			default: break;
		}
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

void ControlElement::unmarkSelectedAll()
{
	foreach(ControlElement* e, ControlElement::mElements)
	{
		e->mIsSelected = false;
		e->desideVisual();
	}
}

void ControlElement::unmarkErrorAll()
{
	foreach(ControlElement* e, ControlElement::mElements)
	{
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

void ControlElement::unmarkAll()
{
	unmarkSelectedAll();
	unmarkErrorAll();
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


void ControlElement::addSelectionRect(const QRectF& r)
{
	Q_ASSERT(mScene);
	mSelection = mScene->addRect( r );
}

void ControlElement::updateSelectionRect(const QRectF& r)
{
	Q_ASSERT(mScene);
	if( mSelection )
	{
		mSelection->setRect(r);
		mSelection->setPen(Qt::NoPen);
		mSelection->setBrush(Qt::NoBrush);
	}
}



ControlElement* ControlElement::onMouseMove(const QPointF& pt)
{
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
	foreach(ControlElement* e, ControlElement::mElements)
	{
		if( e->isPointInside(pt) )
		{
			e->markSelected(true);
			return e;
		}
	}

	return nullptr;
}
