# Roadmap
## Upcoming
- Finish permissions-related features.
- Implementation of accrued claim blocks.
- Claiming tool
- Investigation tool
- Virtual Visualization through fake block packet

## 08-03-2026
- Allow claim owners to trust players with event limitation inside a claim depending on trust. Therefore, unauthorized events won't be tolerated by now. In addition, they can also trust everyone with "@a", "all", "public", or "everyone" as input on the player parameter.
- Revamped database tables to satisfy features needs.
- Added claiming rules; limiting players from claiming a land for fairness.
  - Detection for overlapping claims.
  - Added minimum radius limitation on claiming a land.

## 08-01-2026
- Prevent explosion events inside a land claim.
- Proper custom slash command handler for efficiency and reliability.
- Implementation of new custom slash command for beta-testing
  - **/trust \<player\>**
  - **/accesstrust \<player\>**
  - **/containertrust \<player\>**
  - **/permissiontrust \<plauer\>**
  - **/untrust \<player\>**
  - 
## 07-31-2026
- Implementation of SQLite as plugin's database for efficiency, reliability, and thread safe.
  - Prevent unauthorized block place/break.
  - Prevent unauthorized entities/blocks interaction.
  - Protected entities from any unauthorized damages.
- Implementation of custom slash commands for beta-testing
  - **/claim \<radius\>**
  - **/abandonclaim**





