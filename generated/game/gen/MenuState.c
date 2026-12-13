/* MenuState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT MenuState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)MenuState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)MenuState_create,
};
static const As3GcRef MenuState_gcRefs[] = {
	{(uint16_t)offsetof(MenuState, cameras), 0},
	{(uint16_t)offsetof(MenuState, members), 0},
	{(uint16_t)offsetof(MenuState, _sortIndex), 0},
};
const As3Class MenuState_class = {
	"MenuState", &FlxState_class, (void *(*)(void))MenuState_new,
	.gvt = &MenuState_gvt,
	.gcRefs = MenuState_gcRefs,
	.gcRefCount = 3,
};

MenuState *MenuState_new(void)
{
	MenuState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MenuState_class;
	self->length = NAN;
	MenuState_ctor(self);
	return self;
}

/* This is a simple, auto-generated menu (See the flx.py Tutorial on the wiki for more info) */
void MenuState_ctor(MenuState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void MenuState_create(MenuState *self)
{
	FlxText *t = NULL;
	Number _t1;
	uint32_t _t2;
	AS3_SELF(self);
	/* A couple of simple text fields */
	t = FlxText_new(0, (((Number)FlxG_height / 2) - 20), FlxG_width, "FlxTeroids", true);
	FlxText_set_size(t, 32);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	t = (_t1 = (Number)(((int64_t)FlxG_height - 30)), _t2 = FlxG_width, FlxText_new(0, _t1, _t2, NativeText_lang("MenuState.create#3", "click to play"), true));
	FlxText_set_size(t, 16);
	FlxText_set_alignment(t, "center");
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)t);
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
}

void MenuState_update(MenuState *self)
{
	AS3_SELF(self);
	/* Switch to play state if the mouse is pressed */
	if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
		FlxG_switchState((FlxState *)PlayState_new());
	}
}

void MenuState_static_init(void)
{
}
