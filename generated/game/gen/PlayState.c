/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, playerShip), 0},
	{(uint16_t)offsetof(PlayState, bullets), 0},
	{(uint16_t)offsetof(PlayState, asteroids), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 6,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->timer = NAN;
	PlayState_ctor(self);
	return self;
}

/* This is our main game state, where we initialize all our game objects and do */
/* things like check for game over, perform collisions, etc. */
void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	uint32_t i = 0;
	FlxSprite *sprite = NULL;
	uint32_t numBullets = 0;
	Number _t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	Mouse_hide((Mouse *)FlxG_mouse);
	/* scatter some stars around the background */
	for (_t1 = 0, i = AS3_UINT(_t1), _t1; (int64_t)i < (int64_t)100; i++) {
		sprite = (_t2 = (FlxG_random() * FlxG_width), FlxSprite_new(_t2, (FlxG_random() * FlxG_height), NULL));
		FlxSprite_makeGraphic((FlxSprite *)sprite, 1, 1, 0xffffffffu, false, NULL);
		AS3_NN(FlxSprite *, sprite)->active = false;
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)sprite);
	}
	/* Initialize the list of asteroids, and generate a few right off the bat */
	AS3_STORE_FIELD(FlxGroup *, self, self->asteroids, FlxGroup_new(0));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->asteroids);
	PlayState_spawnAsteroid((PlayState *)self);
	PlayState_spawnAsteroid((PlayState *)self);
	PlayState_spawnAsteroid((PlayState *)self);
	/* Initialize the playerShip and add it to the layer */
	AS3_STORE_FIELD(PlayerShip *, self, self->playerShip, PlayerShip_new());
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->playerShip);
	/* Then instantiate the bullets you fire at your enemies. */
	numBullets = 32;
	AS3_STORE_FIELD(FlxGroup *, self, self->bullets, FlxGroup_new(numBullets));
	for (_t3 = 0, i = AS3_UINT(_t3), _t3; i < numBullets; i++) {
		/* Instantiate a new 2x8 generic sprite offscreen */
		sprite = (FlxSprite *)WrapSprite_new((-100), (-100), NULL);
		FlxSprite_makeGraphic((FlxSprite *)sprite, 8, 2, 0xffffffffu, false, NULL);
		AS3_NN(FlxSprite *, sprite)->width = 10;
		/* We're going to exaggerate the bullet'sprite bounding box a little */
		AS3_NN(FlxSprite *, sprite)->height = 10;
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->offset)->x = (-1);
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->offset)->y = (-4);
		AS3_NN(FlxSprite *, sprite)->exists = false;
		FlxGroup_add((FlxGroup *)self->bullets, (FlxBasic *)sprite);
		/* Add it to the array of player bullets */
	}
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->bullets);
}

/* The main game loop function */
void PlayState_update(PlayState *self)
{
	AS3_SELF(self);
	/* Count down the new asteroid timer */
	self->timer -= FlxG_elapsed;
	if (self->timer <= 0) {
		PlayState_spawnAsteroid((PlayState *)self);
	}
	/* Pretty much always call the main game loop's parent update. */
	/* This goes and calls update on all the objects you added to this state */
	SUPER(FlxGroup_update((FlxGroup *)self));
	/* Perform collisions between the different objects.  Overlap will */
	/* check to see if any of those sprites touch, and if they do, it will */
	/* call kill() on both of them, which sets 'exists' to false, and 'dead' to true. */
	/* You can optionally pass it a callback function if you want more detailed reactions. */
	FlxG_overlap((FlxBasic *)self->bullets, (FlxBasic *)self->asteroids, any_fn(self, (void *)PlayState_stuffHitStuff), any_obj(NULL));
	/* Check to see if any bullets overlap any asteroids */
	FlxG_overlap((FlxBasic *)self->asteroids, (FlxBasic *)self->playerShip, any_fn(self, (void *)PlayState_stuffHitStuff), any_obj(NULL));
	/* Check to see if any asteroids overlap the playerShip */
	FlxG_collide((FlxBasic *)self->asteroids, NULL, any_obj(NULL));
	/* Bounce asteroids off each other */
	/* If the player died, reset the game */
	if (!(AS3_NN(PlayerShip *, self->playerShip)->exists)) {
		FlxG_resetState();
	}
}

/* Simple overlap handler that just calls "kill()" on the overlapping objects. */
/* In this game, this is called whenever bullets overlap an asteroid, */
/* or when an asteroid overlaps the player's ship. */
void PlayState_stuffHitStuff(PlayState *self, FlxObject *Object1, FlxObject *Object2)
{
	AS3_SELF(self);
	V_FlxBasic_kill(Object1);
	V_FlxBasic_kill(Object2);
}

/* This function resets the timer and adds a new asteroid to the game */
void PlayState_spawnAsteroid(PlayState *self)
{
	Asteroid *asteroid = NULL;
	AS3_SELF(self);
	/* Create a new asteroid and add it to the group */
	asteroid = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)self->asteroids, &Asteroid_class), Asteroid);
	Asteroid_create((Asteroid *)asteroid, 0, 0, 0, 0, NULL);
	self->timer = (1 + (FlxG_random() * 4));
	/* Reset the timer */
}

void PlayState_static_init(void)
{
}
