/* FlxTeroids: the lower screen and the 3D depth of the hand port (game/port.c).
   ADAPTATION: Flash has no second screen and no stereo picture; the left eye is the original frame. */
#include "platform/flash/port_hooks.h"

/* stars far away, big rocks deeper than small ones, the ship on the screen */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	if (as3_is(object, &FlxText_class)) {
		*depth = -0.4f;
	} else if (as3_is(object, &Asteroid_class)) {
		uint32_t w = ((const FlxSprite *)object)->frameWidth;
		*depth = w >= 64 ? 0.5f : w >= 32 ? 0.35f : 0.2f;
	} else if (as3_is(object, &PlayerShip_class)) {
		*depth = 0;
	} else {
		*depth = as3_is(object, &WrapSprite_class) ? 0.1f : 1.0f; /* bullets; the 1x1 stars */
	}
	return true;
}

/* every object of a group that exists, as a dot in the radar */
static void dots(BitmapData *dst, const FlxGroup *g, uint32_t color, int dot)
{
	for (uint32_t i = 0; i < g->members->length; i++) {
		const FlxObject *o = List_getObj(g->members, (int32_t)i);
		if (o == NULL || !o->exists) {
			continue;
		}
		int x = 141 + (int)((o->x + o->width / 2) / FlxG_width * 160), y = 123 + (int)((o->y + o->height / 2) / FlxG_height * 98);
		if (x >= 141 + dot / 2 && y >= 123 + dot / 2 && x + dot - dot / 2 <= 301 && y + dot - dot / 2 <= 221) {
			PortHooks_rect(dst, x - dot / 2, y - dot / 2, dot, dot, color);
		}
	}
}

/* the ship in close-up (where the nose points), speed, rocks, shots, a radar of the field */
/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	char line[64];
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000008u);
	PortHooks_text(dst, 0, 6, 320, "FLXTEROIDS", 16, 0xFFFFFFFFu, "center", NULL);
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL || s->playerShip == NULL || s->asteroids == NULL || s->bullets == NULL) {
		PortHooks_text(dst, 0, 100, 320, "Press A or touch the screen to play", 8, 0xFFFFFFFFu, "center", NULL);
		PortHooks_text(dst, 0, 130, 320, "Left/Right: turn   Up/B/R: thrust   A/L: fire", 8, 0xFF778EA1u, "center", NULL);
		return true;
	}
	const FlxSprite *ship = (const FlxSprite *)s->playerShip;
	PortHooks_rect(dst, 20, 40, 100, 100, 0xFF303040u);
	PortHooks_rect(dst, 22, 42, 96, 96, 0xFF000000u);
	if (ship->framePixels != NULL && ship->frameWidth > 0 && ship->frameHeight > 0) {
		int fw = (int)ship->frameWidth, fh = (int)ship->frameHeight, scale = 96 / (fw > fh ? fw : fh);
		if (scale < 1) {
			scale = 1;
		}
		Matrix m = Matrix_new();
		Matrix_scale(&m, scale, scale);
		Matrix_translate(&m, 20 + (100 - fw * scale) / 2, 40 + (100 - fh * scale) / 2);
		BitmapData_draw(dst, ship->framePixels, &m, NULL, NULL, NULL, false);
	}
	PortHooks_text(dst, 20, 144, 100, "HEADING", 8, 0xFFAAAAAAu, "center", NULL);
	PortHooks_text(dst, 140, 44, 160, "SPEED", 8, 0xFFAAAAAAu, "left", NULL);
	PortHooks_bar(dst, 140, 56, 160, 12, sqrt(ship->velocity->x * ship->velocity->x + ship->velocity->y * ship->velocity->y), 200, 0xFF00F225u);
	int large = 0, medium = 0, small = 0;
	for (uint32_t i = 0; i < s->asteroids->members->length; i++) {
		const FlxSprite *a = List_getObj(s->asteroids->members, (int32_t)i);
		if (a == NULL || !a->exists) {
			continue;
		}
		if (a->frameWidth >= 64) { large++; }
		else if (a->frameWidth >= 32) { medium++; }
		else { small++; }
	}
	snprintf(line, sizeof line, "ROCKS   big %d   mid %d   small %d", large, medium, small);
	PortHooks_text(dst, 140, 80, 180, line, 8, 0xFFFFFFFFu, "left", NULL);
	int flying = FlxGroup_countLiving(s->bullets);
	snprintf(line, sizeof line, "SHOTS IN FLIGHT   %d", flying < 0 ? 0 : flying);
	PortHooks_text(dst, 140, 100, 180, line, 8, 0xFFFFFFFFu, "left", NULL);
	PortHooks_rect(dst, 140, 122, 162, 100, 0xFF303040u);
	PortHooks_rect(dst, 141, 123, 160, 98, 0xFF000000u);
	dots(dst, s->asteroids, 0xFFB0B0B0u, 4);
	dots(dst, s->bullets, 0xFFFFFF00u, 2);
	int x = 141 + (int)((ship->x + ship->width / 2) / FlxG_width * 160), y = 123 + (int)((ship->y + ship->height / 2) / FlxG_height * 98);
	if (ship->exists && x >= 143 && y >= 125 && x <= 299 && y <= 219) {
		PortHooks_rect(dst, x - 2, y - 2, 4, 4, 0xFF00F225u);
	}
	return true;
}
