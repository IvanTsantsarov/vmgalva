#include "label.h"
#include <QPen>
#include <QBrush>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsSimpleTextItem>
#include <QFontMetrics>
#include <QGraphicsPixmapItem>
#include <QColor>


#define LABEL_ROUND_SIZE 30

#define LABEL_TEXT_OFFSET 1
#define LABEL_BORDER 2
#define LABEL_TEXT_OFFSET_ALL  (LABEL_BORDER + LABEL_TEXT_OFFSET)


#define LABEL_PEN_TEXT QPen(QColor(0, 0, 0, 0), 0)
#define LABEL_BRUSH_TEXT QColor(100, 100, 100, 255)

#define LABEL_PEN_BACK QPen(QColor(50, 50, 50, 200), 1)
#define LABEL_BRUSH_BACK QColor(255, 255, 255, 255)

#define LABEL_SHADOW_SIZE 5
#define LABEL_SHADOW_BRUSH QColor(0, 0, 0, 100)


Label::Label(QGraphicsScene* scene, const QFont& font)
{
	mPenText = LABEL_PEN_TEXT;
	mPenBack = LABEL_PEN_BACK;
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

	QPointF ptOffset = QPointF(LABEL_TEXT_OFFSET_ALL, LABEL_TEXT_OFFSET_ALL);

	if( mPath )
	{
		mPath->setPos(mPos);
		mText->setPos(mPos + ptOffset + (mIcon?QPointF(mIcon->boundingRect().width(), 0):QPointF()) );
	}

	if( mIsShadow && mShadow)
		mShadow->setPos( mPos + QPointF(mShadowOffset, mShadowOffset));

	if( mIcon )
		mIcon->setPos(mPos);
}

void Label::setScreenPos(QPoint p)
{
	mScreenPos = p;
	setPos(mScene->views().first()->mapToScene(p));
}

void Label::setPenText(const QPen& pen)
{
	mPenText = pen;
}

void Label::setBrushText(const QBrush& brush)
{
	mBrushText = brush;
}

void Label::enableShadow(bool is)
{
	mIsShadow = is;
}

void Label::show(bool is)
{
	mIsVisible = is;

	if( mPath)
		mPath->setVisible(is);
	if( mShadow && mIsShadow)
		mShadow->setVisible(is);
	if( mText)
		mText->setVisible(is);
}

QPixmap Label::mulAlpha(const QPixmap& pixmap, float alpha)
{
	QImage image = pixmap.toImage();
	for( int x = 0; x < image.width(); x ++)
	for( int y = 0; y < image.height(); y ++)
	{
		QColor rgba = image.pixelColor(x, y);
		rgba.setAlpha((float)rgba.alpha() * alpha);
		image.setPixelColor(x, y, rgba);
	}

	return QPixmap::fromImage(image);
}


void Label::setOpacity(float v)
{
	if( v > 1.0f ) v = 1.0f;
	else
	if( v < 0.0f ) v = 0.0f;

	QColor c;

	c = mPenBack.color();
	mPath->setPen( QColor(c.red(), c.green(), c.blue(), (float)c.alpha() * v) );
	c = mBrushBack.color();
	mPath->setBrush( QColor(c.red(), c.green(), c.blue(), (float)c.alpha() * v) );

	c = mPenText.color();
	mText->setPen( QColor( c.red(), c.green(), c.blue(), (float)c.alpha() * v ) );
	c = mBrushText.color();
	mText->setBrush( QColor( c.red(), c.green(), c.blue(), (float)c.alpha() * v ) );

	if( mIsShadow && mShadow )
		mShadow->setPixmap( mulAlpha( mShadow->pixmap(), v ) );

	if( mIcon )
		mIcon->setPixmap( mulAlpha( mIconPixmap, v ) );
}

void Label::setIcon(const QPixmap& pixmap)
{
	mIconPixmap = pixmap;
	if( mIcon )
		delete mIcon;
	mIcon = mScene->addPixmap(pixmap);
}

void Label::removeIcon()
{
	if( !mIcon)
		return;
	delete mIcon;
	mIcon = nullptr;
	mIconPixmap = QPixmap();
}

void Label::setText(const QString& str)
{
	QFontMetrics fm(mText->font());
	mTextSize = QSizeF(fm.width(str), fm.height());
	mText->setText(str);
	update();
}

QRect Label::screenRect()
{
	return view()->mapFromScene(rect()).boundingRect();
}

void Label::updateScreenPos()
{
	setPos( view()->mapToScene(mScreenPos) );
}

#include <QPainter>
#include <QGraphicsEffect>

void Label::update()
{
	if( mPath)
		delete mPath;

	QPainterPath path;
	QRectF r = mText->boundingRect();
	if( mIcon )
	{
		r.setWidth(r.width() + mIcon->boundingRect().width());
		r.setHeight(r.height() > mIcon->boundingRect().height() ? r.height() : mIcon->boundingRect().height());
	}

	mRect = QRectF(0, 0, r.width() + 2.0*LABEL_BORDER, r.height()  + 2.0*LABEL_BORDER );
	path.setFillRule(Qt::WindingFill);
	path.addRoundRect( mRect, LABEL_ROUND_SIZE);
	path.closeSubpath();
	mPath = mScene->addPath(path, mPenBack, mBrushBack);

	// draw shadow
	if( mIsShadow )
	{
		if( mShadow )
			delete mShadow;

		QPixmap pixmap(mRect.width() + LABEL_SHADOW_SIZE*2, mRect.height() + LABEL_SHADOW_SIZE*2);
		pixmap.fill(QColor(255, 255, 255, 0));
		QPainter paint;
		paint.begin(&pixmap);

		paint.setBrush(LABEL_SHADOW_BRUSH);
		paint.setPen(Qt::NoPen);

		paint.drawPath(path);
		paint.end();
		mShadow = mScene->addPixmap(pixmap);
		mShadow->setPos(mPos + QPointF(mShadowOffset, mShadowOffset));

		QGraphicsBlurEffect* blur = new QGraphicsBlurEffect;
		blur->setBlurRadius(LABEL_SHADOW_SIZE);
		mShadow->setGraphicsEffect(blur);
		mShadow->setZValue(9);
	}


	if( mShadow )
		mShadow->setZValue(9);
	if( mIcon )
		mIcon->setZValue(11);
	mPath->setZValue(10);
	mText->setZValue(11);
	// mPath->setPos(mPos);

	mText->setPen(mPenText);
	mText->setBrush(mBrushText);
}

QGraphicsView*Label::view()
{
	return mScene->views().first();
}

