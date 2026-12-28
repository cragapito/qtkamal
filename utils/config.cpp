#include "config.h"

using namespace std;

config::Defaults::Defaults():
    beam_azimuth  (0.0    ),
    beam_reach    (5.0    ),
    circ_radius   (0.3    ),
    circ_points   (100.0  ),
    circ_opening  (10.0   ),
    gattack       (10.0   ),
    gproj         (10.0   )
{} // Concluir a construção sem instruções

const config::Defaults config::defaults;

void config::applyDefaults()
{
  beam_reach    = defaults.beam_reach;
  beam_azimuth  = defaults.beam_azimuth;
  circ_radius   = defaults.circ_radius;
  circ_points   = defaults.circ_points;
  circ_opening  = defaults.circ_opening;
  gattack       = defaults.gattack;
  gproj         = defaults.gproj;
}

config::config() {
  QSettings settings("qtkamal.ini", QSettings::IniFormat);

  settings.beginGroup("Beam");
    beam_reach    = settings.value("reach_km",  defaults.beam_reach     ).toDouble();
    beam_azimuth  = settings.value("azimuth",   defaults.beam_azimuth   ).toDouble();
  settings.endGroup();

  settings.beginGroup("Circle");
    circ_radius   = settings.value("radius",    defaults.circ_radius    ).toDouble();
    circ_points   = settings.value("points",    defaults.circ_points    ).toDouble();
    circ_opening  = settings.value("opening",   defaults.circ_opening   ).toDouble();
  settings.endGroup(); 

  settings.beginGroup("Gonio");
    gattack       = settings.value("attack",    defaults.gattack        ).toDouble();
    gproj         = settings.value("proj",      defaults.gproj          ).toDouble();
  settings.endGroup();
}

void config::save() {
  QSettings settings("qtkamal.ini", QSettings::IniFormat);

  settings.beginGroup("Beam");
    settings.setValue("reach_km", beam_reach  );
    settings.setValue("azimuth",  beam_azimuth);
  settings.endGroup();

  settings.beginGroup("Circle");
    settings.setValue("radius",   circ_radius );
    settings.setValue("points",   circ_points );
    settings.setValue("opening",  circ_opening);
  settings.endGroup();

  settings.beginGroup("Gonio");
    settings.setValue("attack",   gattack     );
    settings.setValue("proj",     gproj       );
  settings.endGroup();

  settings.sync();
}

void config::reset() {
  QSettings settings("qtkamal.ini", QSettings::IniFormat);
  settings.remove("");
  settings.sync();

  applyDefaults();
}
