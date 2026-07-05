# Bristol Channel Tunnel — Preliminary Hazard Analysis Fault Tree

A simple fault tree supporting a Preliminary Hazard Analysis (PHA) of the
proposed Bristol Channel Tunnel, with the top event:

> **Passengers unable to rapidly reach point of safety**

Open `bristol.fta` in OpenFTA; it references the primary events database
`bristol.ped` in this directory. For a quick look without running OpenFTA,
open `bristol_tree.html` in a web browser — it is a standalone rendering of
the same tree.

## System description (from the PHA brief)

* A 25 km single-bore, twin-track tunnel with a central road for electric
  maintenance vehicles, accessible from either portal.
* Emergency escape points for passenger detraining at 8 km from each portal
  (i.e. at the 8 km and 17 km marks). Each escape leads to a surface station
  via steps and emergency lifts located at the side of the central
  reservation.
* Anti-flood barriers approximately every 2 km. No train may enter the tunnel
  unless all barriers are open, and a barrier must not close between a moving
  train and the next passenger exit point.
* On traction power failure, train batteries must provide independent
  operation for at least 9 km — the worst-case distance from any point in the
  tunnel to the next exit opportunity (portal at 0 km, exits at 8 km and
  17 km, portal at 25 km: maximum gap 9 km).

A *point of safety* is therefore either a tunnel portal or the surface
station above an escape point.

## Tree structure

The top event is an OR over the three ways evacuation can fail:

1. **Train stops in tunnel short of an exit point** — the train cannot carry
   passengers to a portal or escape point:
   * *No motive power*: traction power fails AND the battery backup fails to
     cover the distance to the next exit (battery fails on demand, or its
     range falls below the required 9 km).
   * *Flood barrier closed ahead of the train*: a barrier closure is
     initiated while the train is in the section AND the barrier–train
     interlock (which should inhibit closure between a moving train and the
     next exit point) fails.
   * *Derailment, collision or breakdown* (undeveloped at PHA stage).

2. **Passengers cannot walk to an escape point** after detraining:
   * *Tunnel section floods*: major water ingress AND the anti-flood barriers
     fail to close and contain it.
   * *Fire or smoke* makes the escape route impassable (undeveloped).

3. **Escape point fails to deliver passengers to the surface**:
   * Both routes to the surface station are unavailable (emergency lifts
     unavailable AND steps impassable).
   * Escape point access doors fail to open.

## Notes

* Event probabilities in `bristol.ped` are illustrative per-demand
  placeholders for demonstrating OpenFTA's analysis features (minimal cut
  sets, probability analysis), not validated reliability data.
* Undeveloped events (derailment, water ingress, fire/smoke, degraded battery
  range) mark hazards identified at PHA stage that would be developed further
  in a full system hazard analysis.
