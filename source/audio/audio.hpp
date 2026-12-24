#pragma once

namespace acil3ds {
namespace audio {

void init();
void exit();

void play_tick(bool enabled);
void play_confirm(bool enabled);
void play_error(bool enabled);
void play_alert(bool enabled);

// Real-Time Synthesized Lung Auscultation Cycle (Inspiration + Expiration)
// lung_kind: 0=Normal Vesicular, 1=Fine Crackles (KKY/Fibrosis), 2=Coarse Crackles/Rhonchi (Pneumonia/Bronchitis),
//            3=Expiratory Wheezing (Asthma/COPD), 4=Inspiratory Stridor (Upper Airway), 5=Diminished/Silent (Pnx/Effusion)
void play_lung_cycle(bool enabled, int lung_kind, float proximity_01);

} // namespace audio
} // namespace acil3ds
