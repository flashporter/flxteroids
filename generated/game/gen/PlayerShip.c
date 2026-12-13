/* PlayerShip.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayerShip_ImgShip[] = "ship.png";
static const GameVT PlayerShip_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)PlayerShip_update,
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
static const As3GcRef PlayerShip_gcRefs[] = {
	{(uint16_t)offsetof(PlayerShip, cameras), 0},
	{(uint16_t)offsetof(PlayerShip, velocity), 0},
	{(uint16_t)offsetof(PlayerShip, acceleration), 0},
	{(uint16_t)offsetof(PlayerShip, drag), 0},
	{(uint16_t)offsetof(PlayerShip, maxVelocity), 0},
	{(uint16_t)offsetof(PlayerShip, scrollFactor), 0},
	{(uint16_t)offsetof(PlayerShip, _point), 0},
	{(uint16_t)offsetof(PlayerShip, _rect), 0},
	{(uint16_t)offsetof(PlayerShip, last), 0},
	{(uint16_t)offsetof(PlayerShip, path), 0},
	{(uint16_t)offsetof(PlayerShip, origin), 0},
	{(uint16_t)offsetof(PlayerShip, offset), 0},
	{(uint16_t)offsetof(PlayerShip, scale), 0},
	{(uint16_t)offsetof(PlayerShip, blend), 0},
	{(uint16_t)offsetof(PlayerShip, framePixels), 0},
	{(uint16_t)offsetof(PlayerShip, _animations), 0},
	{(uint16_t)offsetof(PlayerShip, _curAnim), 0},
	{(uint16_t)offsetof(PlayerShip, _callback), 1},
	{(uint16_t)offsetof(PlayerShip, _pixels), 0},
	{(uint16_t)offsetof(PlayerShip, _flashPoint), 0},
	{(uint16_t)offsetof(PlayerShip, _flashRect), 0},
	{(uint16_t)offsetof(PlayerShip, _flashRect2), 0},
	{(uint16_t)offsetof(PlayerShip, _flashPointZero), 0},
	{(uint16_t)offsetof(PlayerShip, _colorTransform), 0},
	{(uint16_t)offsetof(PlayerShip, _matrix), 0},
};
const As3Class PlayerShip_class = {
	"PlayerShip", &WrapSprite_class, (void *(*)(void))PlayerShip_new,
	.gvt = &PlayerShip_gvt,
	.gcRefs = PlayerShip_gcRefs,
	.gcRefCount = 25,
};

PlayerShip *PlayerShip_new(void)
{
	if (!PlayerShip_inited)
		PlayerShip_static_init();
	PlayerShip *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayerShip_class;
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
	self->_thrust = NAN;
	PlayerShip_ctor(self);
	return self;
}

/* This function creates the ship, taking the list of bullets as a parameter */
void PlayerShip_ctor(PlayerShip *self)
{
	SUPER(WrapSprite_ctor((WrapSprite *)self, AS3_INT((((Number)FlxG_width / 2) - 8)), AS3_INT((((Number)FlxG_height / 2) - 8)), NULL));
	FlxSprite_loadRotatedGraphic((FlxSprite *)self, PlayerShip_ImgShip, 32, (-1), false, true);
	WrapSprite_alterBoundingBox((WrapSprite *)self);
	self->_thrust = 0;
}

/* The main game loop function */
void PlayerShip_update(PlayerShip *self)
{
	FlxSprite *bullet = NULL;
	AS3_SELF(self);
	WrapSprite_wrap((WrapSprite *)self);
	/* This is where we handle turning the ship left and right */
	self->angularVelocity = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		self->angularVelocity -= 240;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		self->angularVelocity += 240;
	}
	/* This is where thrust is handled */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	AS3_NN(FlxPoint *, self->acceleration)->y = 0;
	if (AS3_NN(Keyboard *, FlxG_keys)->UP) {
		FlxU_rotatePoint(90, 0, 0, 0, self->angle, self->acceleration);
	}
	if (Input_justPressed((Input *)FlxG_keys, "SPACE")) {
		/* Space bar was pressed!  FIRE A BULLET */
		bullet = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->bullets), NULL), FlxSprite);
		FlxObject_reset((FlxObject *)bullet, (self->x + ((Number)((self->width - AS3_NN(FlxSprite *, bullet)->width)) / 2)), (self->y + ((Number)((self->height - AS3_NN(FlxSprite *, bullet)->height)) / 2)));
		AS3_NN(FlxSprite *, bullet)->angle = self->angle;
		FlxU_rotatePoint(150, 0, 0, 0, AS3_NN(FlxSprite *, bullet)->angle, AS3_NN(FlxSprite *, bullet)->velocity);
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, bullet)->velocity)->x += AS3_NN(FlxPoint *, self->velocity)->x;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, bullet)->velocity)->y += AS3_NN(FlxPoint *, self->velocity)->y;
	}
}

bool PlayerShip_inited;
void PlayerShip_static_init(void)
{
	if (PlayerShip_inited)
		return;
	PlayerShip_inited = true;
	WrapSprite_static_init();
}
