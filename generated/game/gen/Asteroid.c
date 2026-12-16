/* Asteroid.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Asteroid_ImgSmall[] = "small.png";
const char Asteroid_ImgMedium[] = "medium.png";
const char Asteroid_ImgLarge[] = "large.png";
static const GameVT Asteroid_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Asteroid_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Asteroid_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Asteroid_gcRefs[] = {
	{(uint16_t)offsetof(Asteroid, cameras), 0},
	{(uint16_t)offsetof(Asteroid, velocity), 0},
	{(uint16_t)offsetof(Asteroid, acceleration), 0},
	{(uint16_t)offsetof(Asteroid, drag), 0},
	{(uint16_t)offsetof(Asteroid, maxVelocity), 0},
	{(uint16_t)offsetof(Asteroid, scrollFactor), 0},
	{(uint16_t)offsetof(Asteroid, _point), 0},
	{(uint16_t)offsetof(Asteroid, _rect), 0},
	{(uint16_t)offsetof(Asteroid, last), 0},
	{(uint16_t)offsetof(Asteroid, path), 0},
	{(uint16_t)offsetof(Asteroid, origin), 0},
	{(uint16_t)offsetof(Asteroid, offset), 0},
	{(uint16_t)offsetof(Asteroid, scale), 0},
	{(uint16_t)offsetof(Asteroid, blend), 0},
	{(uint16_t)offsetof(Asteroid, framePixels), 0},
	{(uint16_t)offsetof(Asteroid, _animations), 0},
	{(uint16_t)offsetof(Asteroid, _curAnim), 0},
	{(uint16_t)offsetof(Asteroid, _callback), 1},
	{(uint16_t)offsetof(Asteroid, _pixels), 0},
	{(uint16_t)offsetof(Asteroid, _flashPoint), 0},
	{(uint16_t)offsetof(Asteroid, _flashRect), 0},
	{(uint16_t)offsetof(Asteroid, _flashRect2), 0},
	{(uint16_t)offsetof(Asteroid, _flashPointZero), 0},
	{(uint16_t)offsetof(Asteroid, _colorTransform), 0},
	{(uint16_t)offsetof(Asteroid, _matrix), 0},
};
const As3Class Asteroid_class = {
	"Asteroid", &WrapSprite_class, (void *(*)(void))Asteroid_new,
	.gvt = &Asteroid_gvt,
	.gcRefs = Asteroid_gcRefs,
	.gcRefCount = 25,
};

Asteroid *Asteroid_new(void)
{
	if (!Asteroid_inited)
		Asteroid_static_init();
	Asteroid *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Asteroid_class;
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
	Asteroid_ctor(self);
	return self;
}

/* Asteroid constructor - doesn't do much since */
/* we want to be able to easily recycle asteroids later... */
void Asteroid_ctor(Asteroid *self)
{
	SUPER(WrapSprite_ctor((WrapSprite *)self, 0, 0, NULL));
	self->elasticity = 1;
	/* bouncy! */
	self->antialiasing = true;
	/* Smooth rotations */
}

/* This function actually creates the asteroid */
Asteroid *Asteroid_create(Asteroid *self, int32_t X, int32_t Y, Number VelocityX, Number VelocityY, const void *Size)
{
	int32_t initial_velocity = 0;
	Number _t1;
	FlxPoint *_t2;
	Number _t3;
	FlxPoint *_t4;
	Number _t5;
	FlxPoint *_t6;
	FlxPoint *_t7;
	Number _t8;
	FlxPoint *_t9;
	Number _t10;
	FlxPoint *_t11;
	Number _t12;
	AS3_SELF(self);
	/* This function can be used to reset or revive an asteroid too, so flip all these flags back on */
	self->exists = true;
	self->visible = true;
	self->active = true;
	FlxObject_set_solid((FlxObject *)self, true);
	FlxSprite_loadRotatedGraphic((FlxSprite *)self, (((Size == NULL)) ? Asteroid_ImgLarge : Size), 100, (-1), false, true);
	WrapSprite_alterBoundingBox((WrapSprite *)self);
	if (Size == NULL) {
		self->mass = 9;
	} else if (Size == Asteroid_ImgMedium) {
		self->mass = 3;
	} else {
		self->mass = 1;
	}
	/* Set the asteroids a-rotatin' at a random speed (looks neat) */
	self->angle = (FlxG_random() * 360);
	/* Initialize a splinter of asteroid if necessary */
	if (((X != 0)) || ((Y != 0))) {
		self->x = X;
		self->y = Y;
		AS3_NN(FlxPoint *, self->velocity)->x = VelocityX;
		AS3_NN(FlxPoint *, self->velocity)->y = VelocityY;
		self->angularVelocity = ((_t1 = FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->x), (_t1 + FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->y))));
		return self;
		/* Just return, the rest of the code here is for spawning a new large asteroid */
	}
	/* Let's spawn a giant asteroid! */
	initial_velocity = 20;
	/* The basic idea here is we first try and figure out what side the asteroid */
	/* should come from, and then from there figure out how fast it should go, */
	/* and in what direction.  It looks kinda crazy but it's basically the same */
	/* block of code repeated twice, once for 'vertical' and once for 'horizontal' */
	if (FlxG_random() < 0.5) {
		/* Appearing on the sides */
		if (FlxG_random() < 0.5) {
			/* Appears on the left */
			self->x = ((-64) + AS3_NN(FlxPoint *, self->offset)->x);
			_t2 = self->velocity, AS3_NN(FlxPoint *, _t2)->x = (_t3 = ((Number)initial_velocity / 2), (_t3 + (FlxG_random() * initial_velocity)));
		} else {
			/* Appears on the right */
			self->x = (FlxG_width + AS3_NN(FlxPoint *, self->offset)->x);
			_t4 = self->velocity, AS3_NN(FlxPoint *, _t4)->x = (_t5 = ((Number)(-(Number)initial_velocity) / 2), (_t5 - (FlxG_random() * initial_velocity)));
		}
		self->y = (FlxG_random() * ((FlxG_height - self->height)));
		_t6 = self->velocity, AS3_NN(FlxPoint *, _t6)->y = (((FlxG_random() * initial_velocity) * 2) - initial_velocity);
	} else {
		/* Appearing on top or bottom */
		if (FlxG_random() < 0.5) {
			/* Appears above */
			self->y = ((-64) + AS3_NN(FlxPoint *, self->offset)->y);
			_t7 = self->velocity, AS3_NN(FlxPoint *, _t7)->y = (_t8 = ((Number)initial_velocity / 2), (_t8 + (FlxG_random() * initial_velocity)));
		} else {
			/* Appears below */
			self->y = (FlxG_height + AS3_NN(FlxPoint *, self->offset)->y);
			_t9 = self->velocity, AS3_NN(FlxPoint *, _t9)->y = (_t10 = ((Number)(-(Number)initial_velocity) / 2), (_t10 + (FlxG_random() * initial_velocity)));
		}
		self->x = (FlxG_random() * ((FlxG_width - self->width)));
		_t11 = self->velocity, AS3_NN(FlxPoint *, _t11)->x = (((FlxG_random() * initial_velocity) * 2) - initial_velocity);
	}
	self->angularVelocity = ((_t12 = FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->x), (_t12 + FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->y))));
	return self;
	return NULL;
}

void Asteroid_update(Asteroid *self)
{
	Number _t1;
	AS3_SELF(self);
	WrapSprite_wrap((WrapSprite *)self);
	if (FlxObject_justTouched((FlxObject *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_ANY)))) {
		self->angularVelocity = ((_t1 = FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->x), (_t1 + FlxU_abs(AS3_NN(FlxPoint *, self->velocity)->y))));
	}
}

/* Asteroids are so simple that we don't even have to override their game loop. */
/* BUT we do want to override their "kill" function.  FlxG.overlapArrays() will call */
/* this whenever a bullet overlaps an asteroid.  We want to make sure it makes babies! */
void Asteroid_kill(Asteroid *self)
{
	int32_t initial_velocity = 0;
	uint32_t slot = 0;
	const void *size = NULL;
	int32_t numChunks = 0;
	uint32_t i = 0;
	Number ax = NAN;
	Number ay = NAN;
	Number avx = NAN;
	Number avy = NAN;
	Asteroid *asteroid = NULL;
	AS3_SELF(self);
	/* Default kill behavior - sets exists to false, and dead to true (useful for complex animations) */
	SUPER(FlxBasic_kill((FlxBasic *)self));
	/* Don't spawn chunks if this was the smallest asteroid bit */
	if ((int64_t)self->frameWidth <= (int64_t)32) {
		return;
	}
	/* Spawn new asteroid chunks */
	initial_velocity = 20;
	/* Need to figure out what size of chunk to show */
	if ((int64_t)self->frameWidth >= (int64_t)64) {
		size = Asteroid_ImgMedium;
		initial_velocity = AS3_INT(((Number)initial_velocity * 2));
	} else {
		size = Asteroid_ImgSmall;
		initial_velocity = AS3_INT(((Number)initial_velocity * 3));
	}
	/* Figure out how many chunks to generate */
	numChunks = AS3_INT((2 + (FlxG_random() * 3)));
	/* For each chunk generate a new asteroid, filling in old slots in the list whenever possible. */
	for (i = 0; (int64_t)i < (int64_t)numChunks; i++) {
		/* Figure out the speed and position of the new asteroid chunk */
		ax = (self->x + ((Number)self->width / 2));
		ay = (self->y + ((Number)self->height / 2));
		avx = (((FlxG_random() * initial_velocity) * 2) - initial_velocity);
		avy = (((FlxG_random() * initial_velocity) * 2) - initial_velocity);
		/* Actually create the new asteroid object in the asteroids group */
		asteroid = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->asteroids), &Asteroid_class), Asteroid);
		Asteroid_create((Asteroid *)asteroid, AS3_INT(ax), AS3_INT(ay), avx, avy, size);
	}
}

bool Asteroid_inited;
void Asteroid_static_init(void)
{
	if (Asteroid_inited)
		return;
	Asteroid_inited = true;
	WrapSprite_static_init();
}
