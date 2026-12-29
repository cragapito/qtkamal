#include "kml.h"
#include "qtpointitem.h"
#include "utils/networkicon.h"

#include <QDomText>
#include <QFileInfo>
#include <QFileDialog>
#include <QApplication>
#include <QTemporaryFile>
#include <QDirIterator>
#include <QSet>

kml::kml(QWidget *parent, kamalTree *wt, styleFold *styFold) {
  this->sty = styFold;
  this->doc = new QDomDocument;
  this->wtree = wt;
  this->parent = parent;
  this->filename = "";
  this->zfilename = nullptr;
}

bool kml::readfile() {
  #ifdef QUAZIP
    filename = QFileDialog::getOpenFileName(parent, QObject::tr("Abrir arquivo"), QDir::homePath(),
                                   QObject::tr("Files (*.kml *.kmz)"));
  #else
    filename = QFileDialog::getOpenFileName(parent, QObject::tr("Abrir arquivo"), QDir::homePath(),
                                   QObject::tr("Files (*.kml)"));
  #endif

  QApplication::setOverrideCursor(Qt::WaitCursor);
  if (!filename.isEmpty()) {
    this->readfile(filename);
    QApplication::restoreOverrideCursor();
    return true;
  }
  QApplication::restoreOverrideCursor();
  return false;
}

bool kml::readfile(QString name) {
  // BUG: Ao carregar um arquivo por cima do outro, preservar o primeiro.
  filename = name;

  QString ext = name.right(1);
  if (ext.toLower() == 'z') {
      kmz2kmltmp();
  } else {
      zfilename = nullptr;
  }

  // BUG: Movimentar estes itens leva a segfault, eles estão desabilitados mas são selecionáveis
  QTreeWidgetItemIterator it(wtree);
  while (*it) {
    if ((*it)->parent()) {
      (*it)->setDisabled(true);
    }
    it++;
  }

  QXmlGet xmlGet = QXmlGet();

  if (!xmlGet.load(filename)) {
    QApplication::restoreOverrideCursor();

    QMessageBox::warning(parent, "Aviso",
        "Arquivo não suportado ou corrompido");

    return false;
  }

  if (xmlGet.find("Document")) {
    xmlGet.descend();
    xmlGet = xmlGet.restricted();
  }

  if (xmlGet.find("name"))
    wtree->setHeaderLabel(xmlGet.getString());

  QString style;

  while (xmlGet.findNext("Style")) {
    style = xmlGet.getAttributeString("id");
    xmlGet.descend();
    xmlGet.findAndDescend("IconStyle");
    xmlGet.findAndDescend("Icon");
    xmlGet.find("href");
    sty->addStyle(style, QUrl(xmlGet.getString()));
    xmlGet.rise();
    xmlGet.rise();
    xmlGet.rise();
  }

  while (xmlGet.findNext("StyleMap")) {
    style = xmlGet.getAttributeString("id");
    xmlGet.descend();
    xmlGet.findAndDescend("Pair");
    xmlGet.find("styleUrl");
    if (xmlGet.getString().contains("#")) {
      /*
       * Se o estilo estiver definido em outro local ele
       * estará definido antes do caracter #
       */
      sty->addMappedStyle(style, xmlGet.getString().split("#").at(1));
    }

    xmlGet.rise();
    xmlGet.rise();
  }

  while (xmlGet.findNext("Placemark"))
    parsePlaceMark(xmlGet.element(), xmlGet);

  while (xmlGet.findNext("Folder")) {
    parseFolder(xmlGet);
  }

  *doc = xmlGet.document();

  wtree->groupPoints->setExpanded(true);

  this->save();

  return true;
}

void kml::parseFolder(QXmlGet xmlGet) {
  xmlGet.descend();

  while (xmlGet.findNext("Folder")) {
    parseFolder(xmlGet);
  }

  while (xmlGet.findNext("Placemark")) {
    parsePlaceMark(xmlGet.element(), xmlGet);
  }
}

void kml::parsePlaceMark(QDomElement e, QXmlGet xmlGet) {
  Q_UNUSED(xmlGet);

  QString placeName = e.firstChildElement("name").text().trimmed();
  if (placeName.isEmpty())
    return;

  QString style;
  QString styleUrl = e.firstChildElement("styleUrl").text().trimmed();
  if (styleUrl.contains("#")) {
    style = styleUrl.split("#").at(1);
  }

  for (QDomElement point = e.firstChildElement("Point"); !point.isNull();
       point = point.nextSiblingElement("Point")) {
    QDomElement coordinates = point.firstChildElement("coordinates");
    if (coordinates.isNull())
      continue;

    QStringList values = coordinates.text().split(",");
    qtpointitem *pi = new qtpointitem();
    pi->setText(0, placeName);
    pi->element = e;

    if (values.count() >= 2) {
      pi->pc->x = values.at(1).trimmed().toDouble();
      pi->pc->y = values.at(0).trimmed().toDouble();
    }

    pi->style = style.isEmpty() ? "sn_place" : style;
    sty->setIconStyle(pi->style, pi);
    wtree->groupPoints->addChild(pi);
  }

  for (QDomElement geometry = e.firstChildElement("MultiGeometry"); !geometry.isNull();
       geometry = geometry.nextSiblingElement("MultiGeometry")) {
    qtbeamitem *bi = new qtbeamitem();
    bi->element = e;
    bi->setText(0, placeName);
    bi->alcance = geometry.attribute("alcance").toDouble();
    bi->bm->daz = geometry.attribute("azimute").toDouble();
    bi->beamType = geometry.attribute("tipo").toInt() ? bi->ERM : bi->MAN;

    for (QDomElement line = geometry.firstChildElement("LineString"); !line.isNull();
         line = line.nextSiblingElement("LineString")) {
      QDomElement coordinates = line.firstChildElement("coordinates");
      if (coordinates.isNull())
        continue;

      QStringList values = coordinates.text().split(",");
      if (values.count() >= 2) {
        bi->bm->source->x = values.at(1).trimmed().toDouble();
        bi->bm->source->y = values.at(0).trimmed().toDouble();
        bi->bm->proj(bi->alcance);
      }

      bi->style = style;
      sty->setIconStyle(style, bi);
      if (bi->beamType == bi->MAN)
        wtree->groupBeans->addChild(bi);
      else
        wtree->groupERMs->addChild(bi);
    }

    if (bi->parent() == nullptr)
      delete bi;
  }

  for (QDomElement polygon = e.firstChildElement("Polygon"); !polygon.isNull();
       polygon = polygon.nextSiblingElement("Polygon")) {
    QDomElement ring = polygon.firstChildElement("outerBoundaryIs")
                           .firstChildElement("LinearRing");

    qtcircleitem *ci = new qtcircleitem();
    ci->element = e;
    ci->setText(0, placeName);
    ci->radius = ring.attribute("radius").toDouble();
    ci->points = ring.attribute("points").toDouble();
    ci->azimute = ring.attribute("azimute").toDouble();
    ci->abertura = ring.attribute("abertura").toDouble();
    ci->tipoSelect = ring.attribute("tipo").toInt();

    QStringList center = ring.attribute("center").split(",");
    if (center.count() >= 2) {
      ci->center->x = center.at(1).trimmed().toDouble();
      ci->center->y = center.at(0).trimmed().toDouble();
      ci->calc();
    }

    ci->style = style;
    wtree->groupCircles->addChild(ci);
    sty->setIconStyle(style, ci);
    wtree->groupCircles->setExpanded(true);
  }
}

bool kml::save() {
  QXmlPut xmlPut = QXmlPut(QXmlGet(*doc));

  if (filename.isEmpty()) {
    #ifdef QUAZIP
      filename = QFileDialog::getSaveFileName(parent, QObject::tr("Salvar arquivo"), QDir::homePath(),
                                   QObject::tr("Files (*.kml *.kmz)"));
    #else
      filename = QFileDialog::getSaveFileName(parent, QObject::tr("Salvar arquivo"), QDir::homePath(),
                                   QObject::tr("Files (*.kml)"));
    #endif
  }

  QApplication::setOverrideCursor(Qt::WaitCursor);

  // NOTE: Verificar implicações de não salvar o arquivo "Sem nome" (usuário cancelando o diálogo).
  // Cada alteração solicitará o diálogo novamente e não há outra forma de salvar.
  if (filename.isEmpty()) {
      QApplication::restoreOverrideCursor();
      return false;
      filename = "Sem nome";
  }

  QString lowerFilename = filename.toLower();
  if (!lowerFilename.endsWith(".kml") && !lowerFilename.endsWith(".kmz")) {
    filename.append(".kmz");
  }

  QString ext = filename.right(1);
  if (ext.toLower() == 'z') {
      if (zfilename == nullptr) {
          zfilename = filename;
          if (!dirtmp.isValid()) {
              QApplication::restoreOverrideCursor();
              QMessageBox::critical(parent, "Erro",
                                    "Falha ao criar pasta de trabalho temporária.");
              QApplication::quit();
              return false;
          }
          filename = dirtmp.path() + QDir::separator()
                   + QFileInfo(zfilename).baseName() + ".kml";
      }
  }

  addStylesToFile();

  QString fname;
  (zfilename == NULL) ? fname = QString(QFileInfo(filename).baseName())
                      : fname = QString(QFileInfo(zfilename).baseName());
  // The extra firstChild() call which will actually access the text node and enable you to change the value
  doc->firstChildElement("kml").firstChildElement("Document").firstChildElement("name").firstChild().setNodeValue( fname );
  wtree->setHeaderLabel(fname);

  if (!xmlPut.save( filename )) {
    QApplication::restoreOverrideCursor();
    QApplication::restoreOverrideCursor(); // Sem a segunda chamada o cursor permanece ocupado.
    QMessageBox::critical(parent, "Erro",
                          "Não foi possível gravar arquivo" + QString(filename));
    QApplication::quit();
  }

  if ( zfilename != NULL ) {
      kmltmp2kmz();
  }

  QApplication::restoreOverrideCursor();
  return true;
}

void kml::newFile() {
  QXmlPut xmlPut("kml");
  xmlPut.setAttributeString("xmlns", "http://www.opengis.net/kml/2.2");
  xmlPut.setAttributeString("xmlns:gx", "http://www.google.com/kml/ext/2.2");
  xmlPut.setAttributeString("xmlns:kml", "http://www.opengis.net/kml/2.2");
  xmlPut.setAttributeString("xmlns:atom", "http://www.w3.org/2005/Atom");
  xmlPut.descend("Document");
  // NOTE: Verificar implicações de não salvar o arquivo se vazio.
  //if (filename.isEmpty())
  //  this->save();

  QString fname;
  ( zfilename == NULL )?
      fname = filename:
      fname = zfilename;
  xmlPut.putString("name", QString(QFileInfo(fname).baseName()));
  wtree->setHeaderLabel(QString(QFileInfo(fname).baseName()));

  *doc = xmlPut.document();
  addStylesToFile();

  // NOTE: Verificar implicações de não salvar o arquivo novo.
  //this->save();
}

void kml::addStylesToFile() {
  QDomElement document = doc->elementsByTagName("Document").at(0).toElement();
  if (document.isNull())
    return;

  QSet<QString> existingStyles;
  QDomNodeList styles = doc->elementsByTagName("Style");
  for (int i = 0; i < styles.size(); ++i) {
    QDomElement styleElement = styles.at(i).toElement();
    existingStyles.insert(styleElement.attribute("id"));
  }

  foreach (const QString &style, sty->mappedUrl.keys()) {
    if (existingStyles.contains(style))
      continue;

    QDomElement styleElement = doc->createElement("Style");
    styleElement.setAttribute("id", style);

    QDomElement iconStyle = doc->createElement("IconStyle");
    QDomElement icon = doc->createElement("Icon");
    QDomElement href = doc->createElement("href");
    href.appendChild(doc->createTextNode(sty->mappedUrl[style].toString()));
    icon.appendChild(href);
    iconStyle.appendChild(icon);

    QDomElement scale = doc->createElement("scale");
    scale.appendChild(doc->createTextNode("1"));
    iconStyle.appendChild(scale);
    styleElement.appendChild(iconStyle);

    if (sty->mappedLineColor.contains(style)) {
      QDomElement lineStyle = doc->createElement("LineStyle");
      QDomElement color = doc->createElement("color");
      color.appendChild(doc->createTextNode(sty->mappedLineColor[style]));
      lineStyle.appendChild(color);
      QDomElement width = doc->createElement("width");
      width.appendChild(doc->createTextNode(sty->mappedLineWidth[style]));
      lineStyle.appendChild(width);
      styleElement.appendChild(lineStyle);
    }

    if (sty->mappedPolyColor.contains(style)) {
      QDomElement polyStyle = doc->createElement("PolyStyle");
      QDomElement color = doc->createElement("color");
      color.appendChild(doc->createTextNode(sty->mappedPolyColor[style]));
      polyStyle.appendChild(color);
      styleElement.appendChild(polyStyle);
    }

    document.appendChild(styleElement);
  }
}

void kml::update(qtbeamitem *item) {
  if (!doc->hasChildNodes())
    this->newFile();

  if (item->isDisabled()) {
    item->element = QDomElement();
    item->setDisabled(false);
  }

  // Cria estrutura vazia caso não exista nenhuma e atribui ao item.
  if (item->element.isNull()) {
    QDomNode docref =
        doc->firstChildElement("kml").firstChildElement("Document");
    QDomElement placemark = doc->createElement("Placemark");
    docref.appendChild(placemark);
    QDomElement name = doc->createElement("name");
    placemark.appendChild(name);
    QDomElement styleurl = doc->createElement("styleUrl");
    placemark.appendChild(styleurl);
    QDomText style;
    if (item->beamType == item->MAN)
      style = doc->createTextNode("#sn_man");
    if (item->beamType == item->ERM)
      style = doc->createTextNode("#sn_erm");
    styleurl.appendChild(style);
    QDomElement multigeometry = doc->createElement("MultiGeometry");
    placemark.appendChild(multigeometry);
    QDomElement linesource = doc->createElement("Point");
    multigeometry.appendChild(linesource);
    QDomElement coordinates = doc->createElement("coordinates");
    linesource.appendChild(coordinates);
    QDomElement linestring = doc->createElement("LineString");
    multigeometry.appendChild(linestring);
    QDomElement tessellate = doc->createElement("tessellate");
    linestring.appendChild(tessellate);
    tessellate.appendChild(doc->createTextNode("1"));
    QDomElement linecoord = doc->createElement("coordinates");
    linestring.appendChild(linecoord);
    item->element = placemark;
  }

  QDomElement tagname = item->element.firstChildElement("name");
  QDomText newname =
      doc->createTextNode(QString::fromStdString(item->bm->source->name));
  tagname.removeChild(tagname.childNodes().at(0));
  tagname.appendChild(newname);

  QDomElement tagstyle = item->element.firstChildElement("styleUrl");
  QDomText newstyle;
  if (sty->isInternalStyle(item->style) || item->style.isEmpty()) {
    if (item->beamType == item->MAN)
      newstyle = doc->createTextNode("#sn_man");
    if (item->beamType == item->ERM)
      newstyle = doc->createTextNode("#sn_erm");
  } else {
    newstyle = doc->createTextNode(QString("#") + item->style);
  }
  tagstyle.removeChild(tagstyle.childNodes().at(0));
  tagstyle.appendChild(newstyle);

  QDomElement multi = item->element.firstChildElement("MultiGeometry");

  multi.setAttribute("tipo", QString::number(item->beamType));
  multi.setAttribute("alcance", QString::number(item->alcance));
  multi.setAttribute("azimute", QString::number(item->bm->daz));

  QDomElement coordsource = multi.firstChildElement("Point");
  coordsource = coordsource.firstChildElement("coordinates");
  QDomText newcoordsource =
      doc->createTextNode(QString::number(item->bm->source->y, 'g', 12) + ", " +
                          QString::number(item->bm->source->x, 'g', 12));
  coordsource.removeChild(coordsource.childNodes().at(0));
  coordsource.appendChild(newcoordsource);

  QDomElement coord = multi.firstChildElement("LineString");
  coord = coord.firstChildElement("coordinates");
  QDomText newcoord = doc->createTextNode(
      QString::number(item->bm->source->y, 'g', 12) + "," +
      QString::number(item->bm->source->x, 'g', 12) + ",0 " +
      QString::number(item->bm->scope->y, 'g', 12) + "," +
      QString::number(item->bm->scope->x, 'g', 12) + ",0 ");
  coord.removeChild(coord.childNodes().at(0));
  coord.appendChild(newcoord);

  this->save();
}

void kml::update(qtpointitem *item) {
  if (!doc->hasChildNodes())
    this->newFile();

  if (item->isDisabled()) {
    item->element = QDomElement();
    item->setDisabled(false);
  }

  // Cria estrutura vazia caso não exista nenhuma e atribui ao item.
  if (item->element.isNull()) {
    QDomNode docref =
        doc->firstChildElement("kml").firstChildElement("Document");
    QDomElement placemark = doc->createElement("Placemark");
    docref.appendChild(placemark);
    QDomElement name = doc->createElement("name");
    placemark.appendChild(name);
    QDomElement styleurl = doc->createElement("styleUrl");
    placemark.appendChild(styleurl);
    QDomText style = doc->createTextNode("#sn_place"); // Default Point Style
    styleurl.appendChild(style);
    QDomElement point = doc->createElement("Point");
    placemark.appendChild(point);
    QDomElement coordinates = doc->createElement("coordinates");
    point.appendChild(coordinates);
    item->element = placemark;
  }

  QDomElement tagname = item->element.firstChildElement("name");
  QDomText newname =
      doc->createTextNode(QString::fromStdString(item->pc->name));
  tagname.removeChild(tagname.childNodes().at(0));
  tagname.appendChild(newname);

  QDomElement tagstyle = item->element.firstChildElement("styleUrl");
  if (tagstyle.isNull()) {
    tagstyle = doc->createElement("styleUrl");
    item->element.insertBefore(tagstyle, item->element.firstChildElement("Point"));
  }
  QString pointStyle = item->style.isEmpty() ? "sn_place" : item->style;
  while (!tagstyle.firstChild().isNull())
    tagstyle.removeChild(tagstyle.firstChild());
  tagstyle.appendChild(doc->createTextNode("#" + pointStyle));

  QDomElement coord = item->element.firstChildElement("Point");
  coord = coord.firstChildElement("coordinates");
  QDomText newcoord =
      doc->createTextNode(QString::number(item->pc->y, 'g', 12) + ", " +
                          QString::number(item->pc->x, 'g', 12));
  coord.removeChild(coord.childNodes().at(0));
  coord.appendChild(newcoord);

  this->save();
}

void kml::update(qtcircleitem *item) {
  if (!doc->hasChildNodes())
    this->newFile();

  if (item->isDisabled()) {
    item->element = QDomElement();
    item->setDisabled(false);
  }

  // Cria estrutura vazia caso não exista nenhuma e atribui ao item.
  if (item->element.isNull()) {
    QDomNode docref =
        doc->firstChildElement("kml").firstChildElement("Document");
    QDomElement place = doc->createElement("Placemark");
    docref.appendChild(place);
    QDomElement elname = doc->createElement("name");
    place.appendChild(elname);
    QDomElement elstyle = doc->createElement("styleUrl");
    place.appendChild(elstyle);
    QDomText styledflt = doc->createTextNode("#sn_cir"); // Default Circle Style
    elstyle.appendChild(styledflt);
    QDomElement elpol = doc->createElement("Polygon");
    place.appendChild(elpol);
    QDomElement bound = doc->createElement("outerBoundaryIs");
    elpol.appendChild(bound);
    QDomElement ring = doc->createElement("LinearRing");
    bound.appendChild(ring); // TODO: Usar elemento google-pro circle
    QDomElement coords = doc->createElement("coordinates");
    ring.appendChild(coords);
    item->element = place;
  }

  QDomElement tagname = item->element.firstChildElement("name");
  QDomText newname =
      doc->createTextNode(QString::fromStdString(item->center->name));
  while (!tagname.firstChild().isNull())
    tagname.removeChild(tagname.firstChild());
  tagname.appendChild(newname);

  QDomElement tagstyle = item->element.firstChildElement("styleUrl");
  if (tagstyle.isNull()) {
    tagstyle = doc->createElement("styleUrl");
    item->element.insertBefore(tagstyle, item->element.firstChildElement("Polygon"));
  }
  QString circleStyle = item->style.isEmpty() ? "sn_cir" : item->style;
  while (!tagstyle.firstChild().isNull())
    tagstyle.removeChild(tagstyle.firstChild());
  tagstyle.appendChild(doc->createTextNode("#" + circleStyle));

  QDomElement coord = item->element.firstChildElement("Polygon");
  coord = coord.firstChildElement("outerBoundaryIs");
  coord = coord.firstChildElement("LinearRing");
  coord.setAttribute("tipo", item->tipoSelect);
  coord.setAttribute("radius", item->radius);
  coord.setAttribute("points", item->points);
  coord.setAttribute("azimute", item->azimute);
  coord.setAttribute("abertura", item->abertura);
  coord.setAttribute("center", QString::number(item->center->y, 'g', 12) +
                                   ", " +
                                   QString::number(item->center->x, 'g', 12));
  coord = coord.firstChildElement("coordinates");
  QDomText newcoord = doc->createTextNode(item->perimeter);
  coord.removeChild(coord.childNodes().at(0));
  coord.appendChild(newcoord);

  this->save();
}

void kml::update(QString style, QString modelStyle) {
  if (sty->mappedStyle.contains(style) && !sty->mappedStyle[style].isEmpty())
    style = sty->mappedStyle[style];

  QDomElement document = doc->elementsByTagName("Document").at(0).toElement();
  if (document.isNull())
    return;

  QDomElement styleElement;
  QDomNodeList styles = doc->elementsByTagName("Style");
  for (int i = 0; i < styles.size(); ++i) {
    QDomElement candidate = styles.at(i).toElement();
    if (candidate.attribute("id") == style) {
      styleElement = candidate;
      break;
    }
  }

  if (styleElement.isNull()) {
    styleElement = doc->createElement("Style");
    styleElement.setAttribute("id", style);
    document.appendChild(styleElement);

    QDomElement iconStyle = doc->createElement("IconStyle");
    QDomElement icon = doc->createElement("Icon");
    QDomElement href = doc->createElement("href");
    href.appendChild(doc->createTextNode(sty->mappedUrl.value(style).toString()));
    icon.appendChild(href);
    iconStyle.appendChild(icon);
    QDomElement scale = doc->createElement("scale");
    scale.appendChild(doc->createTextNode("1"));
    iconStyle.appendChild(scale);
    styleElement.appendChild(iconStyle);
  }

  if (sty->mappedLineColor.contains(modelStyle)) {
    QDomElement lineStyle = styleElement.firstChildElement("LineStyle");
    if (lineStyle.isNull()) {
      lineStyle = doc->createElement("LineStyle");
      styleElement.appendChild(lineStyle);
    }

    QDomElement color = lineStyle.firstChildElement("color");
    if (color.isNull()) {
      color = doc->createElement("color");
      lineStyle.appendChild(color);
    }
    while (!color.firstChild().isNull()) color.removeChild(color.firstChild());
    color.appendChild(doc->createTextNode(sty->mappedLineColor.value(modelStyle)));

    QDomElement width = lineStyle.firstChildElement("width");
    if (width.isNull()) {
      width = doc->createElement("width");
      lineStyle.appendChild(width);
    }
    while (!width.firstChild().isNull()) width.removeChild(width.firstChild());
    width.appendChild(doc->createTextNode(sty->mappedLineWidth.value(modelStyle)));
  }

  if (sty->mappedPolyColor.contains(modelStyle)) {
    QDomElement polyStyle = styleElement.firstChildElement("PolyStyle");
    if (polyStyle.isNull()) {
      polyStyle = doc->createElement("PolyStyle");
      styleElement.appendChild(polyStyle);
    }

    QDomElement color = polyStyle.firstChildElement("color");
    if (color.isNull()) {
      color = doc->createElement("color");
      polyStyle.appendChild(color);
    }
    while (!color.firstChild().isNull()) color.removeChild(color.firstChild());
    color.appendChild(doc->createTextNode(sty->mappedPolyColor.value(modelStyle)));
  }

  this->save();
}

void kml::kmz2kmltmp() {
  this->zfilename = this->filename;

  if (!dirtmp.isValid()) {
    QApplication::restoreOverrideCursor();
    QMessageBox::critical(parent, "Erro",
                          "Falha ao criar pasta de trabalho temporária.");
    QApplication::quit();
    return;
  }

#ifdef QUAZIP
  JlCompress::extractDir(zfilename, dirtmp.path());

  QString extractedKml;
  QDirIterator it(dirtmp.path(), QStringList() << "*.kml", QDir::Files,
                  QDirIterator::Subdirectories);
  while (it.hasNext()) {
    QString candidate = it.next();
    if (QFileInfo(candidate).fileName().compare("doc.kml", Qt::CaseInsensitive) == 0) {
      extractedKml = candidate;
      break;
    }
    if (extractedKml.isEmpty())
      extractedKml = candidate;
  }

  if (extractedKml.isEmpty()) {
    QApplication::restoreOverrideCursor();
    QMessageBox::critical(parent, "Erro",
                          "Nenhum arquivo KML encontrado dentro do KMZ.");
    QApplication::quit();
    return;
  }
  filename = extractedKml;

  //qDebug() << "Original file " << zfilename;
  //qDebug() << "Working on " << filename;
#else
  qDebug() << "Quazip option was not compiled!";
  QMessageBox::critical(parent, "Erro",
                        "Esta versão não foi compilada com suporte a kmz!");
#endif
}

void kml::kmltmp2kmz() {
#ifdef QUAZIP
  JlCompress::compressDir( zfilename, dirtmp.path() + QDir::separator() );
  //qDebug() << "Writting " << zfilename;
#endif
}

void kml::remove(QTreeWidgetItem *item) {
  QDomElement e;

  if (dynamic_cast<qtpointitem *>(item)) {
    e = dynamic_cast<qtpointitem *>(item)->element;
  }

  if (dynamic_cast<qtbeamitem *>(item)) {
    e = dynamic_cast<qtbeamitem *>(item)->element;
  }

  if (dynamic_cast<qtcircleitem *>(item)) {
    e = dynamic_cast<qtcircleitem *>(item)->element;
  }

  e.parentNode().removeChild(e);

  this->save();
}

kml::~kml()
{
    dirtmp.remove();
}
