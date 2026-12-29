#include "kamaltree.h"

#include "utils/config.h"
#include "utils/qtbeamitem.h"
#include "utils/qtpointitem.h"
#include "utils/qtcircleitem.h"

#include <QApplication>
#include <QDragLeaveEvent>


kamalTree::kamalTree(QWidget *parent) :
    QTreeWidget(parent)
{
    groupPoints  = new QTreeWidgetItem();
    groupBeans   = new QTreeWidgetItem();
    groupERMs    = new QTreeWidgetItem();
    groupCircles = new QTreeWidgetItem();

    addTopLevelItem(groupPoints );
    addTopLevelItem(groupBeans  );
    addTopLevelItem(groupERMs   );
    addTopLevelItem(groupCircles);

    groupPoints->setIcon    (0, QIcon(":/icon/res/open-diamond.png" ));
    groupBeans->setIcon     (0, QIcon(":/icon/res/man.png"          ));
    groupERMs->setIcon      (0, QIcon(":/icon/res/target.png"       ));
    groupCircles->setIcon   (0, QIcon(":/icon/res/circle.png"       ));

    groupPoints->setText    (0, tr("Pontos"             ));
    groupBeans->setText     (0, tr("Feixes Manuais"     ));
    groupERMs->setText      (0, tr("Feixes de Estação"  ));
    groupCircles->setText   (0, tr("Área"               ));

    // disable dropping of leaves as top level items
    invisibleRootItem()->setFlags(    Qt::ItemIsSelectable
                                    | Qt::ItemIsUserCheckable
                                    | Qt::ItemIsEnabled       );

    // top level itens
    groupPoints->setFlags ( Qt::ItemIsUserCheckable | Qt::ItemIsDropEnabled | Qt::ItemIsEnabled );
    groupBeans->setFlags  ( Qt::ItemIsUserCheckable | Qt::ItemIsDropEnabled | Qt::ItemIsEnabled );
    groupERMs->setFlags   ( Qt::ItemIsUserCheckable | Qt::ItemIsDropEnabled | Qt::ItemIsEnabled );
    groupCircles->setFlags( Qt::ItemIsUserCheckable | Qt::ItemIsDropEnabled | Qt::ItemIsEnabled );
}

void kamalTree::SetStyleFold(styleFold *sf)
{
    this->sty = sf;
}

void kamalTree::removeChild(QTreeWidgetItem *child)
{
    this->takeTopLevelItem( this->indexOfTopLevelItem( child ) );
    map->remove( child );
    delete child;
}

void kamalTree::dropEvent(QDropEvent *event)
{
    QTreeWidgetItem *target = itemAt(event->pos());
    if ( !target ) {
        event->ignore();
        return;
    }

    QTreeWidgetItem *targetGroup = target->parent() ? target->parent() : target;
    if ( targetGroup != groupPoints && targetGroup != groupBeans
         && targetGroup != groupERMs && targetGroup != groupCircles ) {
        event->ignore();
        return;
    }

    const QList<QTreeWidgetItem *> itens = this->selectedItems();
    const bool isMove = (event->proposedAction() == Qt::MoveAction);

    QApplication::setOverrideCursor(Qt::WaitCursor);

    for (QTreeWidgetItem *item : itens)
    {
        // Ignore null, top-level group items, and disabled items left over from previous files.
        if ( !item || !item->parent() || item->isDisabled() ) {
            continue;
        }

        auto *beam   = dynamic_cast<qtbeamitem*>(item);
        auto *point  = dynamic_cast<qtpointitem*>(item);
        auto *circle = dynamic_cast<qtcircleitem*>(item);

        if ( !beam && !point && !circle ) {
            // item unsupported
            continue;
        }

        bool converted = false;

        if ( targetGroup == groupPoints && beam ) {
            toPoint( beam, groupPoints );
            converted = true;
        } else if ( targetGroup == groupPoints && circle ) {
            toPoint( circle, groupPoints );
            converted = true;
        } else if ( targetGroup == groupBeans && point ) {
            toBeam( point, qtbeamitem::MAN, groupBeans );
            converted = true;
        } else if ( targetGroup == groupERMs && point ) {
            toBeam( point, qtbeamitem::ERM, groupERMs );
            converted = true;
        } else if ( targetGroup == groupBeans && circle ) {
            toBeam( circle, qtbeamitem::MAN, groupBeans );
            converted = true;
        } else if ( targetGroup == groupERMs && circle ) {
            toBeam( circle, qtbeamitem::ERM, groupERMs );
            converted = true;
        } else if ( targetGroup == groupBeans && beam ) {
            toBeam( beam, qtbeamitem::MAN, groupBeans );
            converted = true;
        } else if ( targetGroup == groupERMs && beam ) {
            toBeam( beam, qtbeamitem::ERM, groupERMs );
            converted = true;
        } else if ( targetGroup == groupCircles && point ) {
            toCircle( point, groupCircles );
            converted = true;
        } else if ( targetGroup == groupCircles && beam ) {
            toCircle( beam, groupCircles );
            converted = true;
        }

        if ( converted && isMove ) {
            this->removeChild( item );
        }
    }

    QApplication::restoreOverrideCursor();
    if ( isMove ) {
        // Prevent QAbstractItemView::startDrag() from removing rows a second time
        // after removeChild() has already deleted the moved items.
        // Note: Qt::IgnoreAction is used because InternalMove's possibleActions()
        // only contains Qt::MoveAction, so setDropAction(Qt::CopyAction) is ignored.
        event->setDropAction(Qt::IgnoreAction);
        event->accept();
    } else {
        event->acceptProposedAction();
    }
    emit itemMoved();
}

void kamalTree::clearOldHandler()
{
    QList<QTreeWidgetItem *> disabledItems;

    QTreeWidgetItemIterator it(this);
    while (*it) {
        if ((*it)->isDisabled())
            disabledItems.append(*it);
        ++it;
    }

    for (QTreeWidgetItem *item : disabledItems) {
        if (!item)
            continue;

        QTreeWidgetItem *parent = item->parent();
        if (parent)
            parent->removeChild(item);
        else
            takeTopLevelItem(indexOfTopLevelItem(item));

        delete item;
    }
}

void kamalTree::toPoint(qtbeamitem *bi, QTreeWidgetItem *where)
{
    qtpointitem *pi = new qtpointitem();

    pi->pc->x = bi->bm->source->x;
    pi->pc->y = bi->bm->source->y;
    pi->pc->name = bi->bm->source->name;
    pi->setText(0, bi->text(0) );

    pi->style = "sn_place";
    /*
    ( sty->isInternalStyle( bi->style ) || bi->style.isEmpty() )?
        sty->setIconStyle( "sn_place", pi ):
        sty->setIconStyle(bi->style, pi);
    */

    sty->setIconStyle( "sn_place", pi );

    where->addChild( pi );
    map->update( pi );
    groupPoints->setExpanded( true );
}

void kamalTree::toPoint(qtcircleitem *ci, QTreeWidgetItem *where)
{
    qtpointitem *pi = new qtpointitem();

    pi->pc->x = ci->center->x;
    pi->pc->y = ci->center->y;
    pi->pc->name = ci->center->name;
    pi->setText(0, ci->text(0) );
    pi->style = "sn_place";
    sty->setIconStyle( pi->style, pi );

    where->addChild( pi );
    map->update( pi );
    groupPoints->setExpanded( true );
}

void kamalTree::toBeam(qtpointitem *pi, qtbeamitem::TYPE type, QTreeWidgetItem *where)
{
    qtbeamitem *bi = new qtbeamitem();
    config *cnf = new config();

    bi->bm->source->x       = pi->pc->x;
    bi->bm->source->y       = pi->pc->y;
    bi->bm->source->name    = pi->pc->name;
    bi->bm->daz             = cnf->beam_azimuth;
    bi->alcance             = cnf->beam_reach;
    bi->beamType            = type;
    bi->bm->proj( bi->alcance );
    bi->setText(0, pi->text(0) );

    /*
    if ( sty->isInternalStyle( pi->style ) || pi->style.isEmpty() ) {
        ( type == qtbeamitem::MAN )?
            sty->setIconStyle( "sn_man", bi ):
            sty->setIconStyle( "sn_erm", bi );
    } else {
        ( type == qtbeamitem::MAN )?
            map->update(pi->style, "sn_man"):
            map->update(pi->style, "sn_erm");
        bi->style = pi->style;
        sty->setIconStyle( bi->style, bi );
    }
    */

    ( type == qtbeamitem::MAN )?
        sty->setIconStyle( "sn_man", bi ):
        sty->setIconStyle( "sn_erm", bi );

    ( type == qtbeamitem::MAN )?
        bi->style = "sn_man":
        bi->style = "sn_erm";

    where->addChild( bi );
    map->update( bi );
    ( type == qtbeamitem::MAN )?
        groupBeans->setExpanded(true):
        groupERMs->setExpanded(true);
}

void kamalTree::toBeam(qtbeamitem *bii, qtbeamitem::TYPE type, QTreeWidgetItem *where)
{
    qtbeamitem *bi = new qtbeamitem();

    bi->alcance             = bii->alcance;
    bi->beamType            = type;
    bi->bm->daz             = bii->bm->daz;
    bi->bm->source->x       = bii->bm->source->x;
    bi->bm->source->y       = bii->bm->source->y;
    bi->bm->source->name    = bii->bm->source->name;

    bi->bm->proj( bi->alcance );
    bi->setText(0, bii->text(0));

    /*
    if ( sty->isInternalStyle( bii->style ) || bii->style.isEmpty() ) {
        ( type == qtbeamitem::MAN )?
            sty->setIconStyle( "sn_man", bi ):
            sty->setIconStyle( "sn_erm", bi );
    } else {
        sty->setIconStyle( bii->style, bi );
    }
    */

    ( type == qtbeamitem::MAN )?
        sty->setIconStyle( "sn_man", bi ):
        sty->setIconStyle( "sn_erm", bi );

    ( type == qtbeamitem::MAN )?
        bi->style = "sn_man":
        bi->style = "sn_erm";

    where->addChild( bi );
    map->update( bi );
    ( type == qtbeamitem::MAN )?
        groupBeans->setExpanded(true):
        groupERMs->setExpanded(true);
}

void kamalTree::toBeam(qtcircleitem *ci, qtbeamitem::TYPE type, QTreeWidgetItem *where)
{
    qtbeamitem *bi = new qtbeamitem();

    bi->alcance             = ci->radius;
    bi->beamType            = type;
    bi->bm->source->x       = ci->center->x;
    bi->bm->source->y       = ci->center->y;
    bi->bm->source->name    = ci->center->name;
    bi->bm->daz             = ci->azimute;
    bi->bm->proj( ci->radius );

    bi->setText(0, ci->text(0) );
    ( type == qtbeamitem::MAN )?
        sty->setIconStyle( "sn_man", bi ):
        sty->setIconStyle( "sn_erm", bi );

    ( type == qtbeamitem::MAN )?
        bi->style = "sn_man":
        bi->style = "sn_erm";

    /*
    if ( ! ci->style.isEmpty() )
        bi->style = ci->style;
    */

    where->addChild( bi );
    map->update( bi );
    ( type == qtbeamitem::MAN )?
        groupBeans->setExpanded(true):
        groupERMs->setExpanded(true);
}

void kamalTree::toCircle(qtpointitem *pi, QTreeWidgetItem *where)
{
    qtcircleitem *ci = new qtcircleitem();
    config *cnf = new config();

    ci->center->x       = pi->pc->x;
    ci->center->y       = pi->pc->y;
    ci->center->name    = pi->pc->name;
    ci->abertura        = cnf->circ_opening;
    ci->radius          = cnf->circ_radius;
    ci->points          = cnf->circ_points;
    ci->azimute         = cnf->beam_azimuth;
    ci->tipoSelect      = 0;
    ci->calc();
    ci->setText(0, pi->text(0) );
    ci->style = "sn_cir";
    //ci->style = pi->style;
    sty->setIconStyle( "sn_cir", ci );

    where->addChild( ci );
    map->update( ci );
    groupCircles->setExpanded( true );
}

void kamalTree::toCircle(qtbeamitem *bi, QTreeWidgetItem *where)
{
    qtcircleitem *ci = new qtcircleitem();
    config *cnf = new config();

    ci->center->x       = bi->bm->source->x;
    ci->center->y       = bi->bm->source->y;
    ci->center->name    = bi->bm->source->name;
    ci->azimute         = bi->bm->daz;
    ci->radius          = bi->alcance;
    ci->abertura        = cnf->circ_opening;
    ci->points          = cnf->circ_points;
    ci->tipoSelect      = 1;
    ci->calc();
    ci->setText(0, bi->text(0) );
    ci->style = "sn_cir";
    //ci->style = bi->style;

    sty->setIconStyle( "sn_cir", ci );

    where->addChild( ci );
    map->update( ci );
    groupCircles->setExpanded(true);
}

kamalTree::~kamalTree()
{
    map->~kml();
}
