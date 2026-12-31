# Glass colors & intensity (feature/glass-colors)

Goal: in **Settings → Appearance → Colors and glass**, always expose:

| UI (EN / EL) | Setting | Status |
|---|---|---|
| Custom accent color / Προσαρμοσμένο χρώμα | `AJ_TEMA` + `ajustes_cor_custom_*` | API exists; ensure picker entry |
| Glass intensity / Ένταση γυαλιού | **new** `AJ_VIDRO_INTEN` (or map dens) | to implement |
| Glass transparency / Διαφάνεια | `AJ_VIDRO_OPAC` (`vidroOpacLocal`) | exists; promote OPCA→OPC |
| Glass blur / Θόλωση | `AJ_VIDRO_FOSCO` + quality | exists; promote OPCA→OPC |
| Glass color / Χρώμα γυαλιού | **new** `AJ_VIDRO_COR` | to implement |

## Already present

- `AJ_VIDRO` — Interface de vidro
- `AJ_VIDRO_CONTORNO` — outline
- `AJ_VIDRO_OPAC` — opacity 60–92% via `ajustes_vidro_opacidade()` / `gfx_vidro_opacidade()`
- `AJ_VIDRO_FOSCO` — frosted / no-blur path
- `AJ_VIDRO_QUALIDADE` — quality / smoke / performance
- `AJ_TEMA`, `AJ_COR_LOGO`, `AJ_FUNDO_ACENTO`
- `gfx_vidro_matiz()` — accent wash on glass (not independent glass color)

## Implementation steps

1. **Visibility** — in `src/ajustes_ux_tela.inc` (Aparência › Cores e vidro), change:
   - `OPCA(AJ_VIDRO_OPAC)` → `OPC(...)`
   - `OPCA(AJ_VIDRO_FOSCO)` → `OPC(...)`
   - `OPCA(AJ_VIDRO_QUALIDADE)` → `OPC(...)`  
   Prefer regenerating via `gerar-tela-inc.py` if that is the source of truth.

2. **New enum slots** (append before `AJ_N` only — never reorder existing ids):
   - `AJ_VIDRO_INTEN` — choice 0..4, key `vidroIntenLocal`, dens multiplier ~0.70–1.05 on `GFX_VIDRO_DENS*`
   - `AJ_VIDRO_COR` — choice: Auto (accent) | Neutral | Custom RGB, key `vidroCorLocal` + RGB like accent custom

3. Wire tables in parallel with every other `AJ_*`:
   - `CHAVE[]`, `valorPadrao[]`, `OPCOES[]`, icons, tri help, search keywords, device/portability flags

4. **gfx**
   - Intensity: scale dens argument in `gfx_vidro` / `gfx_vidro_material`
   - Glass color: tint in `gfx_vidro_matiz` / miolo when not Auto

5. **Custom accent**
   - Confirm theme list includes Custom and opens RGB editor (`ajustes_definir_cor_custom`)

6. Tests: extend `tests/tvglass.c` / `tests/ajustes_tri.c` for availability when glass on.

## Note

Full enum + `OPCOES` edits need a full worktree and a build; partial API edits are unsafe if arrays go out of sync with `AJ_N`.
