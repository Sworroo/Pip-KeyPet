# Портреты персонажей

Иллюстрации сгенерированы встроенным ChatGPT Image. PNG здесь приведены к размеру 320 × 320. Мимика накладывается в прошивке.

После замены PNG запусти `python tools/pack_portraits.py`. Если положение лица изменилось, скорректируй координаты в `ui/character.c`.

## Промпт

```text
Make a polished stylized 2D illustration cutout asset for a personal round AMOLED keychain. Subject: {subject}
Front-facing single centered complete chibi subject, upright, with its silhouette large in frame and unclipped. Art direction: professionally illustrated cozy Japanese stationery, crisp continuous warm dark contours thick enough to read at 250 pixels, sophisticated rounded shapes and subtle tonal cel shading, compact bold silhouette, simple cream-and-pastel colors. Do not add a border, any text, badge, frame, floor or floating decor. Transparent background, real alpha.
Production requirement: the character is a layered facial animation base. Leave the entire face between and underneath the upper cheek blush entirely blank, with smooth matching face fur/skin. Absolutely omit eyes, brows, nose, mouth, muzzle lines and any other facial marks in the center; the only face details are two tiny blush marks well out near the left/right sides on the animals, none on the lighthouse keeper. The front of the face must be symmetrical, large, level, and empty enough to overlay eyes and mouth at runtime. Hair and forehead markings stay above this central blank face zone.
```

## Персонажи

- `chiikawa.png` — Chiikawa from Nagano’s original Chiikawa manga: tiny white round bear-like creature, very small round ears, pink cheek blush, no clothing, tiny paws tucked gently by the front of its belly. Keep the ears and body pure warm ivory.
- `hachiware.png` — Hachiware from Nagano’s original Chiikawa manga: tiny ivory-white cat character, pointed periwinkle-blue ears, a large blue split cap on the forehead forming a distinctly inverted V of white face fur down the center, very small white paws, a small blue tail and pink cheek blush.
- `momonga.png` — Momonga from Nagano’s original Chiikawa manga: tiny white Japanese flying squirrel mascot with a rounded face, small fluffy forelock, little rounded ears with pale pink and powder-blue accents, prominent enormous fluffy icy-blue tail curling upward behind the right side, pink cheek blush, tiny paws.
- `usagi.png` — Usagi from Nagano’s original Chiikawa manga: tiny warm butter-yellow rabbit mascot with two signature tall close-set upright ears, coral inner ears, round face, tiny paws in a slightly bouncy stance, and two pink-orange blush marks. Entire original recognizable silhouette.

