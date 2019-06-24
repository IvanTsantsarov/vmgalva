#include <QPen>
#include <QBrush>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsSimpleTextItem>
#include <QFontMetrics>
#include <QGraphicsPixmapItem>
#include <QGraphicsDropShadowEffect>
#include <QColor>

#include "label.h"
#include "svg.h"
#include "logger.h"

#define LABEL_ROUND_SIZE 30

#define LABEL_TEXT_OFFSET 10
#define LABEL_BORDER 20
#define LABEL_TEXT_OFFSET_ALL  (LABEL_BORDER + LABEL_TEXT_OFFSET)


#define LABEL_PEN_TEXT QPen(QColor(0, 0, 0, 0), 0)
#define LABEL_BRUSH_TEXT QColor(100, 100, 100, 255)

#define LABEL_PEN_BACK QPen(QColor(50, 50, 50, 200), 10)
#define LABEL_BRUSH_BACK QColor(255, 255, 255, 255)

#define LABEL_SHADOW_SIZE 20
#define LABEL_SHADOW_COLOR QColor(0, 0, 0, 100)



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

	if( mPath )
	{
		mPath->setPos(mPos);
		mText->setPos(mPos + QPointF(LABEL_TEXT_OFFSET_ALL, LABEL_TEXT_OFFSET_ALL) + (mIcon?QPointF(mIcon->rect().width(), 0):QPointF()) );
	}

	if( mIcon )
		mIcon->setPos(mPos + QPointF(LABEL_TEXT_OFFSET, LABEL_TEXT_OFFSET));
}

void Label::setScreenPos(QPoint p)
{
	mScreenPos = p;
    if( mScene && mScene->views().count() ) {
        setPos(mScene->views().first()->mapToScene(p));
    }
}

void Label::setPenText(const QPen& pen)
{
	mPenText = pen;
    if( mText ) {
        mText->setPen(pen);
    }
}

void Label::setPenBack(const QPen &pen)
{
    mPenBack = pen;
    if( mPath ) {
        mPath->setPen(pen);
    }

}

void Label::setBrushText(const QBrush& brush)
{
    mBrushText = brush;
    if( mText ) {
        mText->setBrush(brush);
    }
}

void Label::setBrushBack(const QBrush &brush)
{
    mBrushBack = brush;
    if( mPath ) {
        mPath->setBrush(brush);
    }
}

void Label::enableShadow(bool is)
{
    mIsShadow = is;
}

void Label::show(bool is)
{
	mIsVisible = is;

    if( mPath ) {
		mPath->setVisible(is);
    }

    if( mText) {
		mText->setVisible(is);
    }

    if( mIcon ) {
		mIcon->show(is);
    }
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

	if( mIcon )
		mIcon->setOpacity(v);
}

void Label::setIcon(const QString& svgPath)
{
	if( mIcon )
		delete mIcon;

	mIcon = new Svg(svgPath, mScene);
}

void Label::removeIcon()
{
	if( !mIcon)
		return;
	delete mIcon;
    mIcon = nullptr;
}

QFont Label::font()
{
    return mText->font();
}

void Label::setText(const QString& str)
{
	QString all;
	QFontMetricsF fm(mText->font());
	mTextSize = QSizeF(0, 0);

	if( mMaxWidth && str.count() )
	{
		QStringList slist = str.split(' ');
		QString row;
		float rowW = 0;
		QStringList::Iterator ilast = slist.end() - 1;
		for( QStringList::Iterator i = slist.begin(); i < slist.end(); i ++ )
		{
			QString s = *i;
			row.append(s);
			rowW += fm.width(row);

            if( (i != ilast) && (rowW > mMaxWidth) && s.length() > 3 )
			{
				all.append(row);
				all.append('\n');
				row.clear();

				if( rowW > mTextSize.width() )
					mTextSize.setWidth(rowW);

				rowW = 0;
				mTextSize.setHeight(mTextSize.height() + fm.height());
			}else
				row.append(' ');
		}
		all.append(row);
	}else
	{
		all = str;
		mTextSize.setWidth(fm.width(all));
		mTextSize.setHeight(fm.height());
	}

	mText->setText(all);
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

QString Label::text()
{
    return mText->text();
}

int Label::textWidth()
{
    QFontMetrics fm( mText->font() );
    return fm.width(mText->text());

}

int Label::textHeight()
{
    QFontMetrics fm( mText->font() );
    return fm.height();
}

#include <QPainter>
#include <QGraphicsEffect>

void Label::update()
{
    QPainterPath path;
	QRectF r = mText->boundingRect();// 0, mTextSize.width(), mTextSize.height());

	if( !r.width() && mTextSize.width() )
		r.setWidth(mTextSize.width());

	if( !r.height() && mTextSize.height() )
		r.setHeight(mTextSize.height());

	if( mIcon )
	{
		r.setWidth(r.width() + mIcon->rect().width());
		r.setHeight(r.height() > mIcon->rect().height() ? r.height() : mIcon->rect().height());
	}

	mRect = QRectF(0, 0, r.width() + 2.0*LABEL_BORDER, r.height()  + 2.0*LABEL_BORDER );
	path.setFillRule(Qt::WindingFill);
	path.addRoundRect( mRect, LABEL_ROUND_SIZE);
	path.closeSubpath();

    if(!mPath) {
        mPath = mScene->addPath(path, mPenBack, mBrushBack);
    }else {
        mPath->setPath(path);
    }

    if( !mText->isVisible() )  {
        mPath->setVisible(false);
    } else
	if( mIsShadow )
	{
		QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
		shadow->setBlurRadius(LABEL_SHADOW_SIZE);
		shadow->setOffset(QPointF(LABEL_SHADOW_SIZE/2, LABEL_SHADOW_SIZE/2));
		shadow->setColor(LABEL_SHADOW_COLOR);
		mPath->setGraphicsEffect(shadow);
	}

	if( mIcon )
		mIcon->setZValue(11);

	mPath->setZValue(10);
	mText->setZValue(11);

	mText->setPen(mPenText);
	mText->setBrush(mBrushText);
}

QGraphicsView*Label::view()
{
	return mScene->views().first();
}

void Label::startBlink(int interval, int pause)
{
    if( mBlinkTime ) {
        return;
    }

    mBlinkInterval = interval;
    mBlinkPause = pause;
    mBlinkTime = gLog.msecReal();
}

void Label::stopBlink(bool isHide )
{
    if( !mBlinkTime ) {
        return;
    }

    mBlinkTime = 0;
    mText->setOpacity(isHide ? 0 : 1.0);
}
