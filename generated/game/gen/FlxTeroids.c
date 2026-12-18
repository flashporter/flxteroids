/* FlxTeroids.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxTeroids_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef FlxTeroids_gcRefs[] = {
	{(uint16_t)offsetof(FlxTeroids, _listeners), 1},
	{(uint16_t)offsetof(FlxTeroids, _dispatchTarget), 1},
	{(uint16_t)offsetof(FlxTeroids, name), 0},
	{(uint16_t)offsetof(FlxTeroids, _mask), 0},
	{(uint16_t)offsetof(FlxTeroids, _maskOwner), 0},
	{(uint16_t)offsetof(FlxTeroids, _parent), 0},
	{(uint16_t)offsetof(FlxTeroids, loadedBy), 0},
	{(uint16_t)offsetof(FlxTeroids, blendMode), 0},
	{(uint16_t)offsetof(FlxTeroids, filters), 0},
	{(uint16_t)offsetof(FlxTeroids, scrollRect), 0},
	{(uint16_t)offsetof(FlxTeroids, opaqueBackground), 1},
	{(uint16_t)offsetof(FlxTeroids, accessibilityProperties), 1},
	{(uint16_t)offsetof(FlxTeroids, scale9Grid), 0},
	{(uint16_t)offsetof(FlxTeroids, _clipBd), 0},
	{(uint16_t)offsetof(FlxTeroids, _filterBd), 0},
	{(uint16_t)offsetof(FlxTeroids, _cacheBd), 0},
	{(uint16_t)offsetof(FlxTeroids, _ct), 0},
	{(uint16_t)offsetof(FlxTeroids, focusRect), 1},
	{(uint16_t)offsetof(FlxTeroids, contextMenu), 1},
	{(uint16_t)offsetof(FlxTeroids, _children), 0},
	{(uint16_t)offsetof(FlxTeroids, hitArea), 0},
	{(uint16_t)offsetof(FlxTeroids, soundTransform), 1},
	{(uint16_t)offsetof(FlxTeroids, _graphics), 0},
	{(uint16_t)offsetof(FlxTeroids, _state), 0},
	{(uint16_t)offsetof(FlxTeroids, _mouse), 0},
	{(uint16_t)offsetof(FlxTeroids, _iState), 0},
	{(uint16_t)offsetof(FlxTeroids, _requestedState), 0},
	{(uint16_t)offsetof(FlxTeroids, _focus), 0},
	{(uint16_t)offsetof(FlxTeroids, _soundTray), 0},
	{(uint16_t)offsetof(FlxTeroids, _soundTrayBars), 0},
	{(uint16_t)offsetof(FlxTeroids, _debugger), 0},
	{(uint16_t)offsetof(FlxTeroids, _replay), 0},
	{(uint16_t)offsetof(FlxTeroids, _replayCancelKeys), 0},
	{(uint16_t)offsetof(FlxTeroids, _replayCallback), 1},
};
const As3Class FlxTeroids_class = {
	"FlxTeroids", &FlxGame_class, (void *(*)(void))FlxTeroids_new,
	.gvt = &FlxTeroids_gvt,
	.gcRefs = FlxTeroids_gcRefs,
	.gcRefCount = 34,
};

FlxTeroids *FlxTeroids_new(void)
{
	if (!FlxTeroids_inited)
		FlxTeroids_static_init();
	FlxTeroids *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxTeroids_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	FlxTeroids_ctor(self);
	return self;
}

void FlxTeroids_ctor(FlxTeroids *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 640, 480, &MenuState_class, 1, 50, 50, false));
	self->forceDebugger = true;
}

bool FlxTeroids_inited;
void FlxTeroids_static_init(void)
{
	if (FlxTeroids_inited)
		return;
	FlxTeroids_inited = true;
	FlxGame_static_init();
}
