/* WrapSprite.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT WrapSprite_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)WrapSprite_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef WrapSprite_gcRefs[] = {
	{(uint16_t)offsetof(WrapSprite, cameras), 0},
	{(uint16_t)offsetof(WrapSprite, velocity), 0},
	{(uint16_t)offsetof(WrapSprite, acceleration), 0},
	{(uint16_t)offsetof(WrapSprite, drag), 0},
	{(uint16_t)offsetof(WrapSprite, maxVelocity), 0},
	{(uint16_t)offsetof(WrapSprite, scrollFactor), 0},
	{(uint16_t)offsetof(WrapSprite, _point), 0},
	{(uint16_t)offsetof(WrapSprite, _rect), 0},
	{(uint16_t)offsetof(WrapSprite, last), 0},
	{(uint16_t)offsetof(WrapSprite, path), 0},
	{(uint16_t)offsetof(WrapSprite, origin), 0},
	{(uint16_t)offsetof(WrapSprite, offset), 0},
	{(uint16_t)offsetof(WrapSprite, scale), 0},
	{(uint16_t)offsetof(WrapSprite, blend), 0},
	{(uint16_t)offsetof(WrapSprite, framePixels), 0},
	{(uint16_t)offsetof(WrapSprite, _animations), 0},
	{(uint16_t)offsetof(WrapSprite, _curAnim), 0},
	{(uint16_t)offsetof(WrapSprite, _callback), 1},
	{(uint16_t)offsetof(WrapSprite, _pixels), 0},
	{(uint16_t)offsetof(WrapSprite, _flashPoint), 0},
	{(uint16_t)offsetof(WrapSprite, _flashRect), 0},
	{(uint16_t)offsetof(WrapSprite, _flashRect2), 0},
	{(uint16_t)offsetof(WrapSprite, _flashPointZero), 0},
	{(uint16_t)offsetof(WrapSprite, _colorTransform), 0},
	{(uint16_t)offsetof(WrapSprite, _matrix), 0},
};
const As3Class WrapSprite_class = {
	"WrapSprite", &FlxSprite_class, NULL,
	.gvt = &WrapSprite_gvt,
	.gcRefs = WrapSprite_gcRefs,
	.gcRefCount = 25,
};

WrapSprite *WrapSprite_new(int32_t X, int32_t Y, const void *Graphic)
{
	if (!WrapSprite_inited)
		WrapSprite_static_init();
	WrapSprite *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &WrapSprite_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->_frameTimer = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_alpha = NAN;
	self->_bakedRotation = NAN;
	WrapSprite_ctor(self, X, Y, Graphic);
	return self;
}

/* This is the constructor - it is just like the FlxSprite constructor, */
/* except we shrink the sprite's bounding box a little bit for more forgiving play. */
void WrapSprite_ctor(WrapSprite *self, int32_t X, int32_t Y, const void *Graphic)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, Graphic));
	WrapSprite_alterBoundingBox((WrapSprite *)self);
}

/* This function reduces the size of the bounding box */
void WrapSprite_alterBoundingBox(WrapSprite *self)
{
	AS3_SELF(self);
	self->width = (self->width * 0.75);
	self->height = (self->height * 0.75);
	FlxSprite_centerOffsets((FlxSprite *)self, false);
}

/* The game loop function */
void WrapSprite_update(WrapSprite *self)
{
	AS3_SELF(self);
	WrapSprite_wrap((WrapSprite *)self);
}

void WrapSprite_wrap(WrapSprite *self)
{
	AS3_SELF(self);
	/* This is the actual wrap effect code.  All this is doing is checking to see */
	/* if the object went off the screen.  If it did, it moves it to the other side. */
	/* It looks kind of crazy but that's because we done shrank up the bounding boxes, */
	/* which requires a little extra math to make sure the graphics don't disappear */
	/* or re-appear too early. */
	if (self->x < ((-(Number)self->frameWidth) + AS3_NN(FlxPoint *, self->offset)->x)) {
		self->x = (FlxG_width + AS3_NN(FlxPoint *, self->offset)->x);
	} else if (self->x > (FlxG_width + AS3_NN(FlxPoint *, self->offset)->x)) {
		self->x = ((-(Number)self->frameWidth) + AS3_NN(FlxPoint *, self->offset)->x);
	}
	if (self->y < ((-(Number)self->frameHeight) + AS3_NN(FlxPoint *, self->offset)->y)) {
		self->y = (FlxG_height + AS3_NN(FlxPoint *, self->offset)->y);
	} else if (self->y > (FlxG_height + AS3_NN(FlxPoint *, self->offset)->y)) {
		self->y = ((-(Number)self->frameHeight) + AS3_NN(FlxPoint *, self->offset)->y);
	}
}

bool WrapSprite_inited;
void WrapSprite_static_init(void)
{
	if (WrapSprite_inited)
		return;
	WrapSprite_inited = true;
	FlxSprite_static_init();
}
