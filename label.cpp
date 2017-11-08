#include "label.h"
#include <QPen>
#include <QBrush>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QFontMetrics>


#define LABEL_ROUND_SIZE 30

#define LABEL_TEXT_OFFSET 1
#define LABEL_BORDER 2
#define LABEL_TEXT_OFFSET_ALL  (LABEL_BORDER + LABEL_TEXT_OFFSET)


#define LABEL_PEN_TEXT QPen(QColor(50, 100, 50, 0), 0)
#define LABEL_BRUSH_TEXT QColor(255, 255, 255, 255)

#define LABEL_PEN_BACK QPen(QColor(100, 50, 50, 100), 1)
#define LABEL_BRUSH_BACK QColor(255, 255, 255, 255)


Label::Label(QGraphicsScene* scene, const QFont& font)
{
	mPenText = LABEL_PEN_TEXT;
	mPenBack = LABEL_PEN_TEXT;
	mBrushText = LABEL_BRUSH_TEXT;
	mBrushBack = LABEL_BRUSH_BACK;

	mScene = scene;
	mText = scene->addSimpleText("", font);
}

Label::~Label()
{
	if( mPath )
		delete mPath;
	if( mText)
		delete mText;
}

void Label::setPos(QPointF p)
{
	mPos = p;
	if( mPath )
	{
		mPath->setPos(mPos);
		mText->setPos( mPos + QPointF(LABEL_TEXT_OFFSET_ALL, LABEL_TEXT_OFFSET_ALL) );
	}
}

void Label::setPenText(const QPen& pen)
{
	mPenText = pen;
}

void Label::setBrushText(const QBrush& brush)
{
	mBrushText = brush;
}

void Label::setText(const QString& str)
{
	QFontMetrics fm(mText->font());
	mTextSize = QSizeF(fm.width(str), fm.height());
	mText->setText(str);
	update();
}

void Label::update()
{
	if( mPath)
		delete mPath;

	QPainterPath path;
	mRect = QRectF(0, 0, mTextSize.width() + 2.0*LABEL_BORDER, mTextSize.height()  + 2.0*LABEL_BORDER );
	path.setFillRule(Qt::WindingFill);
	path.addRoundRect( mRect, LABEL_ROUND_SIZE);
	path.closeSubpath();
	mPath = mScene->addPath(path, mPenBack, mBrushBack);

	mPath->setZValue(10);
	mText->setZValue(11);
	mPath->setPos(mPos);

	mText->setPen(mPenText);
	mText->setBrush(mBrushText);
}
