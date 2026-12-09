/**********************************************************************************************
*   Copyright (c) 2024 Luke Philipsen
*
*   Permission to use, copy, modify, and/or distribute this software for
*   any purpose with or without fee is hereby granted.
*
*   THE SOFTWARE IS PROVIDED “AS IS” AND THE AUTHOR DISCLAIMS ALL
*   WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES
*   OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE
*   FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY
*   DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN
*   AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
*   OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
**********************************************************************************************/

#ifndef RAYTMX_H
    #define RAYTMX_H

#include <ctype.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "raylib.h"
#include "rlgl.h"

#ifndef RAYTMX_DEC
    #define RAYTMX_DEC
#endif

#ifdef __cplusplus
    extern "C" {
#endif

typedef const char *(*GetFileTextCallback)(const char *fileName);

typedef Texture2D (*LoadTextureCallback)(const char *fileName);

enum TmxLogFlags {
    LOG_SKIP_PROPERTIES = 1,
    LOG_SKIP_LAYERS = 2,
    LOG_SKIP_TILE_LAYERS = 4,
    LOG_SKIP_TILES = 8,
    LOG_SKIP_OBJECT_GROUPS = 16,
    LOG_SKIP_OBJECTS = 32,
    LOG_SKIP_IMAGE_LAYERS = 64,
    LOG_SKIP_IMAGES = 128,
    LOG_SKIP_WANG_SETS = 256,
    LOG_SKIP_WANG_TILES = 512
};

typedef enum {
    LAYER_TYPE_TILE_LAYER = 0,
    LAYER_TYPE_OBJECT_GROUP,
    LAYER_TYPE_IMAGE_LAYER,
    LAYER_TYPE_GROUP
} TmxLayerType;

typedef enum {
    PROPERTY_TYPE_STRING = 0,
    PROPERTY_TYPE_INT,
    PROPERTY_TYPE_FLOAT,
    PROPERTY_TYPE_BOOL,
    PROPERTY_TYPE_COLOR,
    PROPERTY_TYPE_FILE,
    PROPERTY_TYPE_OBJECT
} TmxPropertyType;

typedef enum {
    OBJECT_GROUP_DRAW_ORDER_TOP_DOWN = 0,
    OBJECT_GROUP_DRAW_ORDER_INDEX
} TmxObjectGroupDrawOrder;

typedef enum {
    OBJECT_ALIGNMENT_UNSPECIFIED = 0,
    OBJECT_ALIGNMENT_TOP_LEFT,
    OBJECT_ALIGNMENT_TOP,
    OBJECT_ALIGNMENT_TOP_RIGHT,
    OBJECT_ALIGNMENT_LEFT,
    OBJECT_ALIGNMENT_CENTER,
    OBJECT_ALIGNMENT_RIGHT,
    OBJECT_ALIGNMENT_BOTTOM_LEFT,
    OBJECT_ALIGNMENT_BOTTOM,
    OBJECT_ALIGNMENT_BOTTOM_RIGHT
} TmxObjectAlignment;

typedef enum {
    OBJECT_TYPE_RECTANGLE = 0,
    OBJECT_TYPE_ELLIPSE,
    OBJECT_TYPE_POINT,
    OBJECT_TYPE_POLYGON,
    OBJECT_TYPE_POLYLINE,
    OBJECT_TYPE_TEXT,
    OBJECT_TYPE_TILE
} TmxObjectType;

typedef enum {
    HORIZONTAL_ALIGNMENT_LEFT = 0,
    HORIZONTAL_ALIGNMENT_CENTER,
    HORIZONTAL_ALIGNMENT_RIGHT,
    HORIZONTAL_ALIGNMENT_JUSTIFY
} TmxHorizontalAlignment;

typedef enum {
    VERTICAL_ALIGNMENT_TOP = 0,
    VERTICAL_ALIGNMENT_CENTER,
    VERTICAL_ALIGNMENT_BOTTOM
} TmxVerticalAlignment;

typedef enum {
    ORIENTATION_NONE = 0,
    ORIENTATION_ORTHOGONAL,
    ORIENTATION_ISOMETRIC,
    ORIENTATION_STAGGERED,
    ORIENTATION_HEXAGONAL
} TmxOrientation;

typedef enum {
    RENDER_ORDER_RIGHT_DOWN = 0,
    RENDER_ORDER_RIGHT_UP,
    RENDER_ORDER_LEFT_DOWN,
    RENDER_ORDER_LEFT_UP
} TmxRenderOrder;

typedef struct TmxImage {
    char *source;
    Color trans;
    bool hasTrans;
    uint32_t width;
    uint32_t height;
    Texture2D texture;
} TmxImage;

typedef struct TmxTileLayer {
    uint32_t width;
    uint32_t height;
    char *encoding;
    char *compression;
    uint32_t *tiles;
    uint32_t tilesLength;
} TmxTileLayer;

typedef struct TmxTextLine {
    char *content;
    Font font;
    Vector2 position;
    float spacing;
} TmxTextLine;

typedef struct TmxText {
    char *fontFamily;
    uint32_t pixelSize;
    bool wrap;
    Color color;
    bool bold;
    bool italic;
    bool underline;
    bool strikeOut;
    bool kerning;
    TmxHorizontalAlignment halign;
    TmxVerticalAlignment valign;
    char *content;
    TmxTextLine *lines;
    uint32_t linesLength;
} TmxText;

typedef struct TmxProperty {
    TmxPropertyType type;
    char *name;
    char *stringValue;
    int32_t intValue;
    float floatValue;
    bool boolValue;
    Color colorValue;
} TmxProperty;

typedef struct TmxObject {
    TmxObjectType type;
    uint32_t id;
    char *name;
    char *typeString;
    double x;
    double y;
    double width;
    double height;
    double rotation;
    uint32_t gid;
    bool visible;
    char *templateString;

    Vector2 *points;
    uint32_t pointsLength;
    Vector2 *drawPoints;
    TmxText *text;
    TmxProperty *properties;
    uint32_t propertiesLength;
    Rectangle aabb;
} TmxObject;

typedef struct TmxObjectGroup {

    Color color;
    bool hasColor;
    TmxObjectGroupDrawOrder drawOrder;
    TmxObject *objects;
    uint32_t objectsLength;
    uint32_t *ySortedObjects;
} TmxObjectGroup;

typedef struct TmxImageLayer {
    bool repeatX;
    bool repeatY;
    TmxImage image;
    bool hasImage;
} TmxImageLayer;

struct TmxLayer;

typedef struct TmxLayer {
    TmxLayerType type;
    uint32_t id;
    char *name;
    char *classString;
    bool visible;
    double opacity;
    Color tintColor;
    bool hasTintColor;
    int32_t offsetX;
    int32_t offsetY;
    double parallaxX;

    double parallaxY;

    TmxProperty *properties;
    uint32_t propertiesLength;
    struct TmxLayer *layers;
    uint32_t layersLength;
    union {
        TmxTileLayer tileLayer;
        TmxObjectGroup objectGroup;
        TmxImageLayer imageLayer;
    } exact;
} TmxLayer;

typedef struct TmxAnimationFrame {
    uint32_t gid;
    float duration;
} TmxAnimationFrame;

typedef struct TmxAnimation {
    TmxAnimationFrame *frames;
    uint32_t framesLength;
} TmxAnimation;

typedef struct TmxTilesetTile {
    uint32_t id;
    char *classString;
    int32_t x;
    int32_t y;
    uint32_t width;
    uint32_t height;
    TmxImage image;
    bool hasImage;
    TmxAnimation animation;
    bool hasAnimation;
    TmxProperty *properties;
    uint32_t propertiesLength;
    TmxObjectGroup objectGroup;
} TmxTilesetTile;

typedef struct TmxTileset {
    uint32_t firstGid;
    uint32_t lastGid;
    char *source;
    char *name;
    char *classString;
    uint32_t tileWidth;
    uint32_t tileHeight;
    uint32_t spacing;
    uint32_t margin;
    uint32_t tileCount;

    uint32_t columns;
    TmxObjectAlignment objectAlignment;
    int32_t tileOffsetX;
    int32_t tileOffsetY;
    TmxImage image;
    bool hasImage;
    TmxProperty *properties;
    uint32_t propertiesLength;
    TmxTilesetTile *tiles;
    uint32_t tilesLength;
} TmxTileset;

typedef struct TmxTile {
    uint32_t gid;
    Rectangle sourceRect;
    Texture2D texture;
    Vector2 offset;
    Vector2 dimensions;
    TmxAnimation animation;
    bool hasAnimation;
    uint32_t frameIndex;
    float frameTime;
    TmxObjectGroup objectGroup;
} TmxTile;

typedef struct TmxMap {
    char *fileName;
    TmxOrientation orientation;
    TmxRenderOrder renderOrder;
    uint32_t width;
    uint32_t height;
    uint32_t tileWidth;
    uint32_t tileHeight;
    int32_t parallaxOriginX;
    int32_t parallaxOriginY;
    Color backgroundColor;
    bool hasBackgroundColor;
    TmxProperty *properties;
    uint32_t propertiesLength;
    TmxTileset *tilesets;
    uint32_t tilesetsLength;
    TmxLayer *layers;
    uint32_t layersLength;
    TmxTile *gidsToTiles;

    uint32_t gidsToTilesLength;
} TmxMap;

RAYTMX_DEC TmxMap *LoadTMX(const char *fileName);

RAYTMX_DEC TmxMap *LoadTMXFromMemory(const char *content, const char *workingDirectory);

RAYTMX_DEC void UnloadTMX(TmxMap *map);

RAYTMX_DEC void DrawTMX(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport, int posX, int posY,
    Color tint);

RAYTMX_DEC void DrawTMXLayers(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport,
    const TmxLayer *layers, uint32_t layersLength, int posX, int posY, Color tint);

RAYTMX_DEC void AnimateTMX(TmxMap *map);

RAYTMX_DEC bool CheckCollisionTMXObjects(TmxObject object1, TmxObject object2);

RAYTMX_DEC bool CheckCollisionTMXTileLayersRec(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Rectangle rec, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXTileLayersCircle(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 center, float radius, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXTileLayersPoint(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 point, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXTileLayersPoly(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 *points, int pointCount, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXTileLayersPolyEx(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 *points, int pointCount, Rectangle aabb, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXObjectGroupRec(TmxObjectGroup group, Rectangle rec, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXObjectGroupCircle(TmxObjectGroup group, Vector2 center, float radius,
    TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPoint(TmxObjectGroup group, Vector2 point, TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPoly(TmxObjectGroup group, Vector2 *points, int pointCount,
    TmxObject *outputObject);

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPolyEx(TmxObjectGroup group, Vector2 *points, int pointCount,
    Rectangle aabb, TmxObject *outputObject);

RAYTMX_DEC void SetGetFileTextCallbackTMX(GetFileTextCallback callback);

RAYTMX_DEC void SetLoadTextureCallbackTMX(LoadTextureCallback callback);

RAYTMX_DEC void TraceLogTMX(int logLevel, const TmxMap *map);

RAYTMX_DEC void SetTraceLogFlagsTMX(int logFlags);

#ifdef __cplusplus
    }
#endif

#ifdef RAYTMX_IMPLEMENTATION

#ifndef HOXML_IMPLEMENTATION
    #define HOXML_IMPLEMENTATION
#endif
#include "hoxml.h"

#ifdef __cplusplus
    #define ZERO_INIT
#else
    #define ZERO_INIT 0
#endif

#define TMX_LINE_THICKNESS 3.0f

#define FLIP_FLAG_HORIZONTAL 0x80000000
#define FLIP_FLAG_VERTICAL   0x40000000
#define FLIP_FLAG_DIAGONAL   0x20000000
#define FLIP_FLAG_ROTATE_120 0x10000000

typedef enum {
    FORMAT_TMX = 0,
    FORMAT_TSX,
    FORMAT_TX
} RaytmxDocumentFormat;

typedef struct RaytmxExternalTileset {
    TmxTileset tileset;
    bool isSuccess;
} RaytmxExternalTileset;

typedef struct RaytmxObjectTemplate {
    TmxTileset tileset;
    TmxObject object;
    bool isSuccess, hasTileset;
} RaytmxObjectTemplate;

struct RaytmxCachedTextureNode;

typedef struct RaytmxCachedTextureNode {
    char *fileName;
    Texture2D texture;
    struct RaytmxCachedTextureNode *next;
} RaytmxCachedTextureNode;

struct RaytmxCachedTemplateNode;

typedef struct RaytmxCachedTemplateNode {
    char *fileName;
    RaytmxObjectTemplate objectTemplate;
    struct RaytmxCachedTemplateNode *next;
} RaytmxCachedTemplateNode;

struct RaytmxPropertyNode;
typedef struct RaytmxPropertyNode {
    TmxProperty property;
    struct RaytmxPropertyNode *next;
} RaytmxPropertyNode;

struct RaytmxTilesetNode;
typedef struct RaytmxTilesetNode {
    TmxTileset tileset;
    struct RaytmxTilesetNode *next;
} RaytmxTilesetNode;

struct RaytmxTilesetTileNode;
typedef struct RaytmxTilesetTileNode {
    TmxTilesetTile tile;
    struct RaytmxTilesetTileNode *next;
} RaytmxTilesetTileNode;

struct RaytmxAnimationFrameNode;
typedef struct RaytmxAnimationFrameNode {
    TmxAnimationFrame frame;
    struct RaytmxAnimationFrameNode *next;
} RaytmxAnimationFrameNode;

struct RaytmxLayerNode;
typedef struct RaytmxLayerNode {
    TmxLayer layer;
    uint32_t childrenLength;
    struct RaytmxLayerNode *next;
    struct RaytmxLayerNode *parent;
    struct RaytmxLayerNode *childrenRoot;
    struct RaytmxLayerNode *childrenTail;
} RaytmxLayerNode;

struct RaytmxTileLayerTileNode;
typedef struct RaytmxTileLayerTileNode {
    uint32_t gid;
    struct RaytmxTileLayerTileNode *next;
} RaytmxTileLayerTileNode;

struct RaytmxObjectNode;
typedef struct RaytmxObjectNode {
    TmxObject object;
    struct RaytmxObjectNode *next;
} RaytmxObjectNode;

struct RaytmxObjectSortingNode;
typedef struct RaytmxObjectSortingNode {
    double y;
    uint32_t index;
    struct RaytmxObjectSortingNode *next;
} RaytmxObjectSortingNode;

struct RaytmxPolyPointNode;
typedef struct RaytmxPolyPointNode {
    Vector2 point;
    struct RaytmxPolyPointNode *next;
} RaytmxPolyPointNode;

struct RaytmxTextLineNode;
typedef struct RaytmxTextLineNode {
    TmxTextLine line;
    struct RaytmxTextLineNode *next;
} RaytmxTextLineNode;

typedef struct RaytmxState {
    RaytmxDocumentFormat format;
    char documentDirectory[512];
    bool isSuccess;

    RaytmxCachedTextureNode *texturesRoot;
    RaytmxCachedTemplateNode *templatesRoot;
    TmxOrientation mapOrientation;
    TmxRenderOrder mapRenderOrder;
    uint32_t mapWidth;
    uint32_t mapHeight;
    uint32_t mapTileWidth;
    uint32_t mapTileHeight;
    uint32_t mapPropertiesLength;
    int32_t mapParallaxOriginX;
    int32_t mapParallaxOriginY;
    Color mapBackgroundColor;
    bool mapHasBackgroundColor;
    TmxProperty *mapProperties;

    TmxProperty *property;
    TmxTileset *tileset;
    TmxImage *image;
    TmxTilesetTile *tilesetTile;
    TmxAnimationFrame *animationFrame;

    TmxLayer *layer;
    TmxTileLayer *tileLayer;
    TmxObjectGroup *objectGroup;
    TmxImageLayer *imageLayer;
    TmxObject *object;

    RaytmxPropertyNode *propertiesRoot;
    RaytmxPropertyNode *propertiesTail;
    uint32_t propertiesLength;
    uint32_t propertiesDepth;
    RaytmxTilesetNode *tilesetsRoot;
    RaytmxTilesetNode *tilesetsTail;
    uint32_t tilesetsLength;
    RaytmxTilesetTileNode *tilesetTilesRoot;
    RaytmxTilesetTileNode *tilesetTilesTail;
    uint32_t tilesetTilesLength;
    RaytmxAnimationFrameNode *animationFramesRoot;
    RaytmxAnimationFrameNode *animationFramesTail;
    uint32_t animationFramesLength;
    RaytmxLayerNode *layersRoot;
    RaytmxLayerNode *layersTail;
    uint32_t layersLength;
    RaytmxLayerNode *groupNode;
    RaytmxTileLayerTileNode *layerTilesRoot;
    RaytmxTileLayerTileNode *layerTilesTail;
    uint32_t layerTilesLength;
    RaytmxObjectNode *objectsRoot;
    RaytmxObjectNode *objectsTail;
    uint32_t objectsLength;
} RaytmxState;

typedef struct RaytmxTransform {
    Vector2 position;
    Vector2 parallax;
    Vector2 cameraOffset;
} RaytmxTransform;

TmxMap *LoadTMXInternal(RaytmxState *state, const char *content);
RaytmxExternalTileset LoadTSX(RaytmxState *state, const char *fileName);
RaytmxObjectTemplate LoadTX(RaytmxState *state, const char *fileName);
void ParseContent(RaytmxState *state, const char *content);
void ParseDocument(RaytmxState *state, const char *fileName);
void HandleElementBegin(RaytmxState *state, hoxml_context_t *hoxml);
void HandleAttribute(RaytmxState *state, hoxml_context_t *hoxml);
void HandleElementEnd(RaytmxState *state, hoxml_context_t *hoxml);
void FreeState(RaytmxState *state);
void FreeString(char *str);
void FreeTileset(TmxTileset tileset);
void FreeProperty(TmxProperty property);
void FreeLayer(TmxLayer layer);
void FreeObject(TmxObject object);
bool IterateTileLayer(const TmxMap *map, const TmxTileLayer *layer, uint32_t *rawGid, TmxTile *tile,
    Rectangle *tileRect);
void DrawTMXLayersInternal(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport, const TmxLayer *layers,
    uint32_t layersLength, RaytmxTransform transform, Color tint);
void DrawTMXTileLayer(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint);
void DrawTMXLayerTile(const TmxMap *map, Rectangle viewport, RaytmxTransform transform, uint32_t rawGid,
    Rectangle destRect, Color tint);
void DrawTMXObjectTile(const TmxMap *map, Rectangle viewport, uint32_t rawGid, RaytmxTransform transform, float width,
    float height, Color tint);
void DrawTMXObjectGroup(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint);
void DrawTMXImageLayer(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint);
bool CheckCollisionTMXTileLayerObject(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    TmxObject object, TmxObject *outputObject);
bool CheckCollisionTMXObjectGroupObject(TmxObjectGroup group, TmxObject object, TmxObject *outputObject);
void TraceLogTMXTilesets(int logLevel, TmxOrientation orientation, TmxTileset *tilesets, uint32_t tilesetsLength,
    int numSpaces);
void TraceLogTMXProperties(int logLevel, TmxProperty *properties, uint32_t propertiesLength, int numSpaces);
void TraceLogTMXLayers(int logLevel, TmxLayer *layers, uint32_t layersLength, int numSpaces);
void TraceLogTMXObject(int logLevel, TmxObject object, int numSpaces);
void StringCopy(char *destination, const char *source);
TmxProperty *AddProperty(RaytmxState *state);
void AddTileLayerTile(RaytmxState *state, uint32_t rawGid);
TmxTileset *AddTileset(RaytmxState *state);
TmxTilesetTile *AddTilesetTile(RaytmxState *state);
TmxAnimationFrame *AddAnimationFrame(RaytmxState *state);
TmxLayer *AddGenericLayer(RaytmxState *state, bool isGroup);
TmxObject *AddObject(RaytmxState *state);
void AppendLayerTo(TmxMap *map, RaytmxLayerNode *groupNode, RaytmxLayerNode *layersRoot, uint32_t layersLength);
RaytmxCachedTextureNode *LoadCachedTexture(RaytmxState *state, const char *fileName);
RaytmxCachedTemplateNode *LoadCachedTemplate(RaytmxState *state, const char *fileName);
Color GetColorFromHexString(const char *hex);
uint32_t GetGid(uint32_t rawGid, bool *flipX, bool *flipY, bool *flipDiag, bool *rotateHexag120);
void *MemAllocZero(unsigned int size);
const char *GetDirectoryPath2(const char *filePath);
const char *JoinPath(const char *prefix, const char *suffix);
void StringCopyN(char *destination, const char *source, size_t number);
void StringConcatenate(char *destination, const char *source);

RAYTMX_DEC TmxMap *LoadTMX(const char *fileName)
{
    if ((fileName == NULL) || (strlen(fileName) == 0))
    {
        TraceLog(LOG_ERROR, "RAYTMX: Unable to load TMX because the file name was null or empty");
        return NULL;
    }

    RaytmxState state;
    memset(&state, 0, sizeof(RaytmxState));

    StringCopy(state.documentDirectory, GetDirectoryPath2(fileName));

    char *content = LoadFileText(fileName);
    if (content == NULL)
    {
        TraceLog(LOG_ERROR, "RAYTMX: Failed to open TMX file \"%s\"", fileName);
        return NULL;
    }
    else if (strlen(content) == 0)
    {
        TraceLog(LOG_ERROR, "RAYTMX: TMX file \"%s\" is empty", fileName);
        return NULL;
    }

    TmxMap *map = LoadTMXInternal(&state, content);

    if (map != NULL)
    {
        map->fileName = (char *)MemAllocZero((unsigned int)strlen(fileName) + 1);
        StringCopy(map->fileName, GetFileName(fileName));
    }

    UnloadFileText(content);

    FreeState(&state);

    return map;
}

RAYTMX_DEC TmxMap *LoadTMXFromMemory(const char *content, const char *workingDirectory)
{
    if ((content == NULL) || (strlen(content) == 0))
    {
        TraceLog(LOG_ERROR, "RAYTMX: Unable to load TMX from memory because the content was null or empty");
        return NULL;
    }

    RaytmxState state;
    memset(&state, 0, sizeof(RaytmxState));

    if (workingDirectory != NULL) StringCopy(state.documentDirectory, workingDirectory);

    TmxMap *map = LoadTMXInternal(&state, content);

    FreeState(&state);

    return map;
}

TmxMap *LoadTMXInternal(RaytmxState *state, const char *content)
{
    if ((state == NULL) || (content == NULL)) return NULL;

    TmxMap *map = (TmxMap *)MemAllocZero(sizeof(TmxMap));

    state->format = FORMAT_TMX;
    ParseContent(state, content);
    if (!state->isSuccess)
    {
        UnloadTMX(map);
        return NULL;
    }

    map->orientation = state->mapOrientation;
    map->renderOrder = state->mapRenderOrder;
    map->width = state->mapWidth;
    map->height = state->mapHeight;
    map->tileWidth = state->mapTileWidth;
    map->tileHeight = state->mapTileHeight;
    map->backgroundColor = state->mapBackgroundColor;
    map->parallaxOriginX = state->mapParallaxOriginX;
    map->parallaxOriginY = state->mapParallaxOriginY;
    map->hasBackgroundColor = state->mapHasBackgroundColor;

    if (state->mapProperties != NULL)
    {

        map->properties = state->mapProperties;
        map->propertiesLength = state->mapPropertiesLength;
    }

    uint32_t gidsToTilesLength = 0;
    if (state->tilesetsRoot != NULL)
    {

        TmxTileset *tilesets = (TmxTileset *)MemAllocZero(sizeof(TmxTileset)*state->tilesetsLength);

        RaytmxTilesetNode *tilesetIter = state->tilesetsRoot;
        for (uint32_t i = 0; tilesetIter != NULL; i++)
        {
            TmxTileset tileset = tilesetIter->tileset;

            if (tileset.hasImage) tileset.lastGid = tileset.firstGid + tileset.tileCount - 1;

            if (tileset.tilesLength > 0)
            {

                uint32_t greatestID = tileset.lastGid;
                for (uint32_t i = 0; i < tileset.tilesLength; i++)
                {
                    if (greatestID < tileset.tiles[i].id) greatestID = tileset.tiles[i].id;
                }
                tileset.lastGid = tileset.firstGid + greatestID;

            }

            if (gidsToTilesLength < tileset.lastGid + 1) gidsToTilesLength = tileset.lastGid + 1;

            tilesets[i] = tileset;
            tilesetIter = tilesetIter->next;
        }

        map->tilesets = tilesets;
        map->tilesetsLength = state->tilesetsLength;
    }
    else TraceLog(LOG_WARNING, "RAYTMX: The map does not contain any tilesets");

    if (state->layersRoot != NULL)
    {

        AppendLayerTo(map, NULL, state->layersRoot, state->layersLength);
    }
    else TraceLog(LOG_WARNING, "RAYTMX: The map does not contain any layers");

    if (gidsToTilesLength > 0)
    {
        TmxTile *gidsToTiles = (TmxTile *)MemAllocZero(sizeof(TmxTile)*gidsToTilesLength);

        for (uint32_t i = 0; i < map->tilesetsLength; i++)
        {
            TmxTileset *tileset = &(map->tilesets[i]);

            if (tileset->hasImage)
            {

                for (uint32_t j = 0; j < tileset->tilesLength; j++)
                {
                    const TmxTilesetTile tilesetTile = tileset->tiles[j];
                    const uint32_t gid = tileset->firstGid + tilesetTile.id;

                    if (tilesetTile.hasAnimation)
                    {
                        gidsToTiles[gid].hasAnimation = true;
                        gidsToTiles[gid].animation = tilesetTile.animation;

                        for (uint32_t k = 0; k < gidsToTiles[gid].animation.framesLength; k++)
                        {
                            gidsToTiles[gid].animation.frames[k].gid += tileset->firstGid;
                        }
                    }

                    if (tilesetTile.x != 0 || tilesetTile.y != 0 || tilesetTile.width != 0 || tilesetTile.height != 0)
                    {

                        gidsToTiles[gid].sourceRect.x = (float)tilesetTile.x;
                        gidsToTiles[gid].sourceRect.y = (float)tilesetTile.y;
                        gidsToTiles[gid].sourceRect.width = (float)tilesetTile.width;
                        gidsToTiles[gid].sourceRect.height = (float)tilesetTile.height;
                    }
                    gidsToTiles[gid].dimensions.x = (float)tileset->tileWidth;
                    gidsToTiles[gid].dimensions.y = (float)tileset->tileHeight;

                    gidsToTiles[gid].objectGroup = tilesetTile.objectGroup;
                    gidsToTiles[gid].gid = gid;
                }

                for (uint32_t id = 0; id < tileset->tileCount; id++)
                {
                    const uint32_t gid = id + tileset->firstGid;
                    const uint32_t x = id%tileset->columns;
                    const uint32_t y = id/tileset->columns;
                    if (gid >= gidsToTilesLength) continue;

                    gidsToTiles[gid].gid = gid;

                    if ((gidsToTiles[gid].sourceRect.x == 0.0f) && (gidsToTiles[gid].sourceRect.y == 0.0f) &&
                        (gidsToTiles[gid].sourceRect.width == 0.0f) && (gidsToTiles[gid].sourceRect.height == 0.0f))
                    {

                        gidsToTiles[gid].sourceRect.x = (float)(tileset->margin + (x*tileset->tileWidth) +
                            (x*tileset->spacing));
                        gidsToTiles[gid].sourceRect.y = (float)(tileset->margin + (y*tileset->tileHeight) +
                            (y*tileset->spacing));
                        gidsToTiles[gid].sourceRect.width = (float)tileset->tileWidth;
                        gidsToTiles[gid].sourceRect.height = (float)tileset->tileHeight;
                    }

                    gidsToTiles[gid].texture = tileset->image.texture;
                    gidsToTiles[gid].offset.x = (float)tileset->tileOffsetX;
                    gidsToTiles[gid].offset.y = (float)tileset->tileOffsetY;
                    gidsToTiles[gid].dimensions.x = (float)tileset->tileWidth;
                    gidsToTiles[gid].dimensions.y = (float)tileset->tileHeight;
                }
            }
            else
            {
                for (uint32_t j = 0; j < tileset->tilesLength; j++)
                {
                    const TmxTilesetTile tilesetTile = tileset->tiles[j];

                    if (!tilesetTile.hasImage)
                    {
                        TraceLog(LOG_WARNING, "RAYTMX: Skipping tile %d of image collection tileset \"%s\" because "
                            "it has no image", tilesetTile.id, tileset->name != NULL ? tileset->name : "");
                        continue;
                    }

                    const uint32_t gid = tileset->firstGid + tilesetTile.id;
                    if (gid >= gidsToTilesLength) continue;

                    gidsToTiles[gid].gid = gid;
                    gidsToTiles[gid].sourceRect.x = (float)tilesetTile.x;
                    gidsToTiles[gid].sourceRect.y = (float)tilesetTile.y;
                    gidsToTiles[gid].sourceRect.width = (tilesetTile.width != tilesetTile.image.width)?
                        (float)tilesetTile.width : (float)tilesetTile.image.width;
                    gidsToTiles[gid].sourceRect.height = (tilesetTile.height != tilesetTile.image.height)?
                        (float)tilesetTile.height : (float)tilesetTile.image.height;
                    gidsToTiles[gid].dimensions.x = gidsToTiles[gid].sourceRect.width;
                    gidsToTiles[gid].dimensions.y = gidsToTiles[gid].sourceRect.height;
                    gidsToTiles[gid].texture = tilesetTile.image.texture;
                }
            }
        }

        map->gidsToTiles = gidsToTiles;
        map->gidsToTilesLength = gidsToTilesLength;
    }

    return map;
}

RAYTMX_DEC void UnloadTMX(TmxMap *map)
{
    if (map == NULL) return;

    if (map->fileName != NULL) MemFree(map->fileName);

    if (map->properties != NULL)
    {
        for (uint32_t i = 0; i < map->propertiesLength; i++) FreeProperty(map->properties[i]);
        MemFree(map->properties);
    }

    if (map->tilesets != NULL)
    {
        for (uint32_t i = 0; i < map->tilesetsLength; i++) FreeTileset(map->tilesets[i]);
        MemFree(map->tilesets);
    }

    if (map->layers != NULL)
    {
        for (uint32_t i = 0; i < map->layersLength; i++) FreeLayer(map->layers[i]);
        MemFree(map->layers);
    }

    if (map->gidsToTiles != NULL) MemFree(map->gidsToTiles);

    MemFree(map);
}

RAYTMX_DEC void DrawTMX(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport, int posX, int posY,
    Color tint)
{
    if (map == NULL) return;

    if (map->hasBackgroundColor)
    {
        Rectangle backgroundRect;
        backgroundRect.x = (float)posX;
        backgroundRect.y = (float)posY;
        backgroundRect.width = (float)(map->width*map->tileWidth);
        backgroundRect.height = (float)(map->height*map->tileHeight);
        DrawRectangleRec(backgroundRect, map->backgroundColor);
    }

    DrawTMXLayers(map, camera, viewport, map->layers, map->layersLength, posX, posY, tint);
}

RAYTMX_DEC void DrawTMXLayers(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport,
    const TmxLayer *layers, uint32_t layersLength, int posX, int posY, Color tint)
{
    if (map == NULL) return;

    RaytmxTransform transform;
    transform.position.x = (float)posX;
    transform.position.y = (float)posY;
    transform.parallax.x = 1.0f;
    transform.parallax.y = 1.0f;
    transform.cameraOffset.x = 0.0f;
    transform.cameraOffset.y = 0.0f;

    if (camera != NULL)
    {

        transform.cameraOffset.x = camera->target.x - map->parallaxOriginX;
        transform.cameraOffset.y = camera->target.y - map->parallaxOriginY;
    }

    DrawTMXLayersInternal(map, camera, viewport, layers, layersLength, transform, tint);
}

RAYTMX_DEC void AnimateTMX(TmxMap *map)
{
    if (map == NULL) return;

    const float dt = GetFrameTime();

    for (uint32_t gid = 0; gid < map->gidsToTilesLength; gid++)
    {
        TmxTile *tile = &(map->gidsToTiles[gid]);

        if (tile->gid > 0 && tile->hasAnimation && tile->frameIndex < tile->animation.framesLength)
        {
            tile->frameTime += dt;

            if (tile->frameTime > tile->animation.frames[tile->frameIndex].duration)
            {
                tile->frameTime -= tile->animation.frames[tile->frameIndex].duration;

                tile->frameIndex += 1;

                if (tile->frameIndex == tile->animation.framesLength) tile->frameIndex = 0;
            }
        }
    }
}

TmxObject CreateRectangleTMXObject(Rectangle rec)
{
    TmxObject object;
    memset(&object, 0, sizeof(TmxObject));

    object.type = OBJECT_TYPE_RECTANGLE;
    object.x = (double)rec.x;
    object.y = (double)rec.y;
    object.width = (double)rec.width;
    object.height = (double)rec.height;
    object.aabb = rec;

    return object;
}

RAYTMX_DEC bool CheckCollisionTMXTileLayersRec(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Rectangle rec, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0)) return false;

    return CheckCollisionTMXTileLayerObject(map, layers, layersLength, CreateRectangleTMXObject(rec), outputObject);
}

TmxObject CreateCircularTMXObject(Vector2 center, float radius)
{
    TmxObject object;
    memset(&object, 0, sizeof(TmxObject));

    object.type = OBJECT_TYPE_ELLIPSE;
    object.x = (double)(center.x - radius);
    object.y = (double)(center.y - radius);
    object.width = 2.0*(double)radius;
    object.height = 2.0*(double)radius;
    object.aabb.x = center.x - radius;
    object.aabb.y = center.y - radius;
    object.aabb.width = 2.0f*radius;
    object.aabb.height = 2.0f*radius;

    return object;
}

RAYTMX_DEC bool CheckCollisionTMXTileLayersCircle(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 center, float radius, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0)) return false;

    return CheckCollisionTMXTileLayerObject(map, layers, layersLength, CreateCircularTMXObject(center, radius),
        outputObject);
}

TmxObject CreatePointTMXObject(Vector2 point)
{
    TmxObject object;
    memset(&object, 0, sizeof(TmxObject));

    object.type = OBJECT_TYPE_POINT;
    object.x = (double)point.x;
    object.y = (double)point.y;
    object.aabb.x = (float)point.x;
    object.aabb.y = (float)point.y;

    return object;
}

RAYTMX_DEC bool CheckCollisionTMXTileLayersPoint(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 point, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0)) return false;

    return CheckCollisionTMXTileLayerObject(map, layers, layersLength, CreatePointTMXObject(point), outputObject);
}

TmxObject CreatePolygonTMXObject(Vector2 *points, int pointCount, Rectangle *aabb)
{
    TmxObject object;
    memset(&object, 0, sizeof(TmxObject));
    if ((points == NULL) || (pointCount < 3)) return object;

    object.type = OBJECT_TYPE_POLYGON;

    if (aabb != NULL) object.aabb = *aabb;
    else
    {

        float minX = INFINITY;
        float maxX = -INFINITY;
        float minY = INFINITY;
        float maxY = -INFINITY;
        for (int i = 0; i < pointCount; i++)
        {
            if (points[i].x < minX) minX = points[i].x;
            if (points[i].x > maxX) maxX = points[i].x;
            if (points[i].y < minY) minY = points[i].y;
            if (points[i].y > maxY) maxY = points[i].y;
        }

        object.aabb.x = minX;
        object.aabb.y = minY;
        object.aabb.width = maxX - minX;
        object.aabb.height = maxY - minY;
    }

    object.x = 0.0;
    object.y = 0.0;
    object.width = (double)object.aabb.width;
    object.height = (double)object.aabb.height;
    object.points = points;
    object.pointsLength = pointCount;

    return object;
}

RAYTMX_DEC bool CheckCollisionTMXTileLayersPoly(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 *points, int pointCount, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0) || (points == NULL) || (pointCount < 3)) return false;

    return CheckCollisionTMXTileLayerObject(map, layers, layersLength, CreatePolygonTMXObject(points, pointCount, NULL),
        outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXTileLayersPolyEx(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    Vector2 *points, int pointCount, Rectangle aabb, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0) || (points == NULL) || (pointCount < 3)) return false;

    return CheckCollisionTMXTileLayerObject(map, layers, layersLength,
        CreatePolygonTMXObject(points, pointCount, &aabb), outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXObjectGroupRec(TmxObjectGroup group, Rectangle rec, TmxObject *outputObject)
{
    if ((group.objectsLength == 0) || (rec.width < 0.0f) || (rec.height < 0.0f)) return false;

    return CheckCollisionTMXObjectGroupObject(group, CreateRectangleTMXObject(rec), outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXObjectGroupCircle(TmxObjectGroup group, Vector2 center, float radius,
    TmxObject *outputObject)
{
    if ((group.objectsLength == 0) || (radius < 0.0f)) return false;

    return CheckCollisionTMXObjectGroupObject(group, CreateCircularTMXObject(center, radius), outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPoint(TmxObjectGroup group, Vector2 point, TmxObject *outputObject)
{
    if (group.objectsLength == 0) return false;

    return CheckCollisionTMXObjectGroupObject(group, CreatePointTMXObject(point), outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPoly(TmxObjectGroup group, Vector2 *points, int pointCount,
    TmxObject *outputObject)
{
    if ((group.objectsLength == 0) || (points == NULL) || (pointCount < 3)) return false;

    return CheckCollisionTMXObjectGroupObject(group, CreatePolygonTMXObject(points, pointCount, NULL), outputObject);
}

RAYTMX_DEC bool CheckCollisionTMXObjectGroupPolyEx(TmxObjectGroup group, Vector2 *points, int pointCount,
    Rectangle aabb, TmxObject *outputObject)
{
    if ((group.objectsLength == 0) || (points == NULL) || (pointCount < 3)) return false;

    return CheckCollisionTMXObjectGroupObject(group, CreatePolygonTMXObject(points, pointCount, &aabb), outputObject);
}

static GetFileTextCallback loadFileTextOverride = NULL;

RAYTMX_DEC void SetGetFileTextCallbackTMX(GetFileTextCallback callback)
{
    loadFileTextOverride = callback;
}

static LoadTextureCallback loadTextureOverride = NULL;

RAYTMX_DEC void SetLoadTextureCallbackTMX(LoadTextureCallback callback)
{
    loadTextureOverride = callback;
}

static int tmxLogFlags = 0;

RAYTMX_DEC void TraceLogTMX(int logLevel, const TmxMap *map)
{
    if (map == NULL) return;

    switch (map->orientation)
    {
        case ORIENTATION_NONE: TraceLog(logLevel, "orientation: none"); break;
        case ORIENTATION_ORTHOGONAL: TraceLog(logLevel, "orientation: orthogonal"); break;
        case ORIENTATION_ISOMETRIC: TraceLog(logLevel, "orientation: isometric"); break;
        case ORIENTATION_STAGGERED: TraceLog(logLevel, "orientation: staggered"); break;
        case ORIENTATION_HEXAGONAL: TraceLog(logLevel, "orientation: hexagonal"); break;
    }

    switch (map->renderOrder)
    {
        case RENDER_ORDER_RIGHT_DOWN: TraceLog(logLevel, "render order: right-down"); break;
        case RENDER_ORDER_RIGHT_UP: TraceLog(logLevel, "render order: right-up"); break;
        case RENDER_ORDER_LEFT_DOWN: TraceLog(logLevel, "render order: left-down"); break;
        case RENDER_ORDER_LEFT_UP: TraceLog(logLevel, "render order: left-up"); break;
    }

    TraceLog(logLevel, "width: %u tiles", map->width);
    TraceLog(logLevel, "height: %u tiles", map->height);
    TraceLog(logLevel, "tile width: %u pixels", map->tileWidth);
    TraceLog(logLevel, "tile height: %u pixels", map->tileHeight);
    TraceLog(logLevel, "parallax origin X: %d pixels", map->parallaxOriginX);
    TraceLog(logLevel, "parallax origin Y: %d pixels", map->parallaxOriginY);
    if (map->hasBackgroundColor) TraceLog(logLevel, "background color: 0x%08X", map->backgroundColor);

    TraceLogTMXTilesets(logLevel, map->orientation, map->tilesets, map->tilesetsLength, 0);
    TraceLogTMXProperties(logLevel, map->properties, map->propertiesLength, 0);
    TraceLogTMXLayers(logLevel, map->layers, map->layersLength, 0);
}

RAYTMX_DEC void SetTraceLogFlagsTMX(int logFlags)
{
    tmxLogFlags = logFlags;
}

RaytmxExternalTileset LoadTSX(RaytmxState *state, const char *fileName)
{
    RaytmxExternalTileset externalTileset = { ZERO_INIT };
    if ((state == NULL) || (fileName == NULL)) return externalTileset;

    RaytmxState state2;
    memset(&state2, 0, sizeof(RaytmxState));
    state2.format = FORMAT_TSX;

    const char *filePath = JoinPath(state->documentDirectory, fileName);
    if (loadFileTextOverride != NULL) ParseContent(&state2, loadFileTextOverride(filePath));
    else ParseDocument(&state2, filePath);

    if (!state2.isSuccess) return externalTileset;

    if (state2.tilesetsRoot != NULL)
    {

        externalTileset.tileset = state2.tilesetsRoot->tileset;
        externalTileset.isSuccess = true;

        RaytmxTilesetNode *tilesetIter = state2.tilesetsRoot->next;
        while (tilesetIter != NULL)
        {
            FreeTileset(tilesetIter->tileset);
            tilesetIter = tilesetIter->next;
        }
    }
    else TraceLog(LOG_WARNING, "RAYTMX: TSX file (external tileset) \"%s\" does not contain any tilesets", fileName);

    FreeState(&state2);

    return externalTileset;
}

RaytmxObjectTemplate LoadTX(RaytmxState *state, const char *fileName)
{
    RaytmxObjectTemplate objectTemplate = { ZERO_INIT };
    if ((state == NULL) || (fileName == NULL)) return objectTemplate;

    RaytmxState state2;
    memset(&state2, 0, sizeof(RaytmxState));
    state2.format = FORMAT_TX;

    const char *filePath = JoinPath(state->documentDirectory, fileName);
    if (loadFileTextOverride != NULL) ParseContent(&state2, loadFileTextOverride(filePath));
    else ParseDocument(&state2, filePath);

    if (!state2.isSuccess) return objectTemplate;

    if (state2.objectsRoot != NULL)
    {

        objectTemplate.object = state2.objectsRoot->object;
        objectTemplate.isSuccess = true;

        RaytmxObjectNode *objectIter = state2.objectsRoot->next;
        while (objectIter != NULL)
        {
            FreeObject(objectIter->object);
            objectIter = objectIter->next;
        }
    }
    else TraceLog(LOG_WARNING, "RAYTMX: TX file (object template) \"%s\" does not contain any objects", fileName);

    if (state2.tilesetsRoot != NULL)
    {

        objectTemplate.tileset = state2.tilesetsRoot->tileset;
        objectTemplate.hasTileset = true;

        RaytmxTilesetNode *tilesetsIter = state2.tilesetsRoot->next;
        while (tilesetsIter != NULL)
        {
            FreeTileset(tilesetsIter->tileset);
            tilesetsIter = tilesetsIter->next;
        }
    }

    FreeState(&state2);

    return objectTemplate;
}

void ParseContent(RaytmxState *state, const char *content)
{
    if ((state == NULL) || (content == NULL)) return;

    state->isSuccess = false;
    size_t contentLength = strlen(content);

    hoxml_context_t hoxml = { ZERO_INIT };
    size_t bufferLength = contentLength;
    char *buffer = (char *)MemAlloc((unsigned int)bufferLength);
    hoxml_init(&hoxml, buffer, bufferLength);

    hoxml_code_t code;
    while ((code = hoxml_parse(&hoxml, content, contentLength)) > HOXML_END_OF_DOCUMENT)
    {
        if (code > HOXML_END_OF_DOCUMENT)
        {
            switch (code)
            {
                case HOXML_ELEMENT_BEGIN: HandleElementBegin(state, &hoxml); break;
                case HOXML_ELEMENT_END: HandleElementEnd(state, &hoxml); break;
                case HOXML_ATTRIBUTE: HandleAttribute(state, &hoxml);
                case HOXML_PROCESSING_INSTRUCTION_BEGIN: break;
                case HOXML_PROCESSING_INSTRUCTION_END: break;
                default: break;
            }
        }
        else if (code < HOXML_END_OF_DOCUMENT)
        {
            switch (code)
            {
                case HOXML_ERROR_INSUFFICIENT_MEMORY:
                {

                    TraceLog(LOG_DEBUG, "RAYTMX: Allocating a new XML parsing buffer due to insufficient memory");
                    bufferLength *= 2;
                    char *newBuffer = (char *)MemAlloc((unsigned int)bufferLength);
                    hoxml_realloc(&hoxml, newBuffer, bufferLength);
                    MemFree(buffer);
                    buffer = newBuffer;
                } continue;
                case HOXML_ERROR_UNEXPECTED_EOF: TraceLog(LOG_ERROR, "RAYTMX: Unexpected end of file"); break;
                case HOXML_ERROR_SYNTAX:
                {
                    TraceLog(LOG_ERROR, "RAYTMX: Invalid syntax: line %d, column %d", hoxml.line, hoxml.column);
                } break;
                case HOXML_ERROR_ENCODING:
                {
                    TraceLog(LOG_ERROR, "RAYTMX: Character encoding error: line %d, column %d", hoxml.line,
                        hoxml.column);
                } break;
                case HOXML_ERROR_TAG_MISMATCH:
                {
                    TraceLog(LOG_ERROR, "RAYTMX: Close tag does not match open tag: line %d, column %d", hoxml.line,
                        hoxml.column);
                } break;
                case HOXML_ERROR_INVALID_DOCUMENT_TYPE_DECLARATION:
                case HOXML_ERROR_INVALID_DOCUMENT_DECLARATION:
                {
                    TraceLog(LOG_ERROR, "RAYTMX: Document (type) declaration error: line %d, column %d", hoxml.line,
                        hoxml.column);
                } break;
                default: break;
            }
        }
    }

    MemFree(buffer);
    state->isSuccess = true;
}

void ParseDocument(RaytmxState *state, const char *fileName)
{
    if ((state == NULL) || (fileName == NULL)) return;

    const char *content = LoadFileText(fileName);
    if (content == NULL)
    {
        TraceLog(LOG_ERROR, "RAYTMX: Failed to open \"%s\"", fileName);
        return;
    }

    StringCopy(state->documentDirectory, GetDirectoryPath2(fileName));

    ParseContent(state, content);

    UnloadFileText((char *)content);
}

void HandleElementBegin(RaytmxState *state, hoxml_context_t *hoxml)
{
    if ((state == NULL) || (hoxml == NULL)) return;

    if (strcmp(hoxml->tag, "map") == 0)
        ;
    else if (strcmp(hoxml->tag, "properties") == 0)
    {

        state->propertiesDepth += 1;
    }
    else if (strcmp(hoxml->tag, "property") == 0) state->property = AddProperty(state);
    else if (strcmp(hoxml->tag, "tileset") == 0) state->tileset = AddTileset(state);
    else if (strcmp(hoxml->tag, "image") == 0)
    {

        if ((state->tilesetTile != NULL) || (state->tileset != NULL) || (state->imageLayer != NULL))
        {

            if (((state->tilesetTile) != NULL && state->tilesetTile->hasImage) ||
                ((state->tileset != NULL) && state->tileset->hasImage) ||
                ((state->imageLayer != NULL) && state->imageLayer->hasImage))
            {
                TraceLog(LOG_WARNING, "RAYTMX: an element contained multiple images; the image on line %d will be "
                    "dropped", hoxml->line);
            }
            else
            {

                if (state->tilesetTile != NULL)
                {
                    state->tilesetTile->hasImage = true;
                    state->image = &(state->tilesetTile->image);
                }
                else if (state->tileset != NULL)
                {
                    state->tileset->hasImage = true;
                    state->image = &(state->tileset->image);
                }
                else if (state->imageLayer != NULL)
                {
                    state->imageLayer->hasImage = true;
                    state->image = &(state->imageLayer->image);
                }
            }
        }
    }
    else if (strcmp(hoxml->tag, "tile") == 0)
    {

        if (state->tileset != NULL) state->tilesetTile = AddTilesetTile(state);
        else if (state->tileLayer != NULL) state->tileLayer->tilesLength = 0;
    }
    else if (strcmp(hoxml->tag, "animation") == 0)
    {
        if (state->tilesetTile != NULL) state->tilesetTile->hasAnimation = true;
    }
    else if (strcmp(hoxml->tag, "frame") == 0) state->animationFrame = AddAnimationFrame(state);
    else if (strcmp(hoxml->tag, "layer") == 0)
    {

        state->layer = AddGenericLayer(state, false);
        state->layer->type = LAYER_TYPE_TILE_LAYER;
        state->tileLayer = &(state->layer->exact.tileLayer);
    }
    else if (strcmp(hoxml->tag, "objectgroup") == 0)
    {
        if (state->tilesetTile != NULL)
        {
            state->objectGroup = &(state->tilesetTile->objectGroup);

        }
        else
        {

            state->layer = AddGenericLayer(state, false);
            state->layer->type = LAYER_TYPE_OBJECT_GROUP;
            state->objectGroup = &(state->layer->exact.objectGroup);
        }
    }
    else if (strcmp(hoxml->tag, "object") == 0)
    {

        if ((state->objectGroup != NULL) || (state->format == FORMAT_TX)) state->object = AddObject(state);
    }
    else if (strcmp(hoxml->tag, "ellipse") == 0)
    {
        if (state->object != NULL)
        {

            state->object->type = OBJECT_TYPE_ELLIPSE;
        }
    }
    else if (strcmp(hoxml->tag, "point") == 0)
    {
        if (state->object != NULL)
        {

            state->object->type = OBJECT_TYPE_POINT;
        }
    }
    else if (strcmp(hoxml->tag, "polygon") == 0)
    {
        if (state->object != NULL)
        {

            state->object->type = OBJECT_TYPE_POLYGON;
        }
    }
    else if (strcmp(hoxml->tag, "polyline") == 0)
    {
        if (state->object != NULL)
        {

            state->object->type = OBJECT_TYPE_POLYLINE;
        }
    }
    else if (strcmp(hoxml->tag, "text") == 0)
    {
        if (state->object != NULL)
        {
            state->object->type = OBJECT_TYPE_TEXT;
            state->object->text = (TmxText *)MemAllocZero(sizeof(TmxText));

            state->object->text->pixelSize = 16;
            state->object->text->color.a = 255;
            state->object->text->kerning = 1;

        }
    }
    else if (strcmp(hoxml->tag, "imagelayer") == 0)
    {

        state->layer = AddGenericLayer(state, false);
        state->layer->type = LAYER_TYPE_IMAGE_LAYER;
        state->imageLayer = &(state->layer->exact.imageLayer);
    }
    else if (strcmp(hoxml->tag, "group") == 0)
    {

        state->layer = AddGenericLayer(state, true);
        state->layer->type = LAYER_TYPE_GROUP;
    }
}

void HandleAttribute(RaytmxState *state, hoxml_context_t *hoxml)
{
    if ((state == NULL) || (hoxml == NULL)) return;

    if (strcmp(hoxml->tag, "map") == 0)
    {
        if (strcmp(hoxml->attribute, "orientation") == 0)
        {
            if (strcmp(hoxml->value, "orthogonal") == 0) state->mapOrientation = ORIENTATION_ORTHOGONAL;
            else if (strcmp(hoxml->value, "isometric") == 0) state->mapOrientation = ORIENTATION_ISOMETRIC;
            else if (strcmp(hoxml->value, "staggered") == 0) state->mapOrientation = ORIENTATION_STAGGERED;
            else if (strcmp(hoxml->value, "hexagonal") == 0) state->mapOrientation = ORIENTATION_HEXAGONAL;
        }
        else if (strcmp(hoxml->attribute, "renderorder") == 0)
        {
            if (strcmp(hoxml->value, "right-down") == 0) state->mapRenderOrder = RENDER_ORDER_RIGHT_DOWN;
            else if (strcmp(hoxml->value, "right-up") == 0) state->mapRenderOrder = RENDER_ORDER_RIGHT_UP;
            else if (strcmp(hoxml->value, "left-down") == 0) state->mapRenderOrder = RENDER_ORDER_LEFT_DOWN;
            else if (strcmp(hoxml->value, "left-up") == 0) state->mapRenderOrder = RENDER_ORDER_LEFT_UP;
        }
        else if (strcmp(hoxml->attribute, "width") == 0) state->mapWidth = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "height") == 0) state->mapHeight = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "tilewidth") == 0) state->mapTileWidth = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "tileheight") == 0) state->mapTileHeight = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "parallaxoriginx") == 0) state->mapParallaxOriginX = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "parallaxoriginy") == 0) state->mapParallaxOriginY = atoi(hoxml->value);
        else if (strcmp(hoxml->attribute, "backgroundcolor") == 0)
        {
            state->mapBackgroundColor = GetColorFromHexString(hoxml->value);
            state->mapHasBackgroundColor = true;
        }
    }
    else if (strcmp(hoxml->tag, "property") == 0)
    {
        if (state->property != NULL)
        {
            if (strcmp(hoxml->attribute, "name") == 0)
            {
                state->property->name = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->property->name, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "type") == 0)
            {
                if (strcmp(hoxml->value, "string") == 0) state->property->type = PROPERTY_TYPE_STRING;
                else if (strcmp(hoxml->value, "int") == 0) state->property->type = PROPERTY_TYPE_INT;
                else if (strcmp(hoxml->value, "float") == 0) state->property->type = PROPERTY_TYPE_FLOAT;
                else if (strcmp(hoxml->value, "bool") == 0) state->property->type = PROPERTY_TYPE_BOOL;
                else if (strcmp(hoxml->value, "color") == 0) state->property->type = PROPERTY_TYPE_COLOR;
                else if (strcmp(hoxml->value, "file") == 0) state->property->type = PROPERTY_TYPE_FILE;
                else if (strcmp(hoxml->value, "object") == 0) state->property->type = PROPERTY_TYPE_OBJECT;

            }
            else if (strcmp(hoxml->attribute, "value") == 0)
            {

                state->property->stringValue = (char *)MemAlloc((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->property->stringValue, hoxml->value);
            }
        }
    }
    else if (strcmp(hoxml->tag, "tileset") == 0)
    {
        if (state->tileset != NULL)
        {
            if (strcmp(hoxml->attribute, "firstgid") == 0) state->tileset->firstGid = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "source") == 0)
            {
                state->tileset->source = (char *)MemAlloc((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tileset->source, hoxml->value);

                const RaytmxExternalTileset externalTileset = LoadTSX(state, hoxml->value);
                if (externalTileset.isSuccess)
                {

                    uint32_t tempFirstGid = state->tileset->firstGid;
                    char *tempSource = state->tileset->source;

                    *(state->tileset) = externalTileset.tileset;

                    state->tileset->firstGid = tempFirstGid;
                    state->tileset->source = tempSource;
                }
            }
            else if (strcmp(hoxml->attribute, "name") == 0)
            {
                state->tileset->name = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tileset->name, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "class") == 0)
            {
                state->tileset->classString = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tileset->classString, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "tilewidth") == 0) state->tileset->tileWidth = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "tileheight") == 0) state->tileset->tileHeight = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "spacing") == 0) state->tileset->spacing = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "margin") == 0) state->tileset->margin = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "tilecount") == 0) state->tileset->tileCount = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "columns") == 0) state->tileset->columns = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "objectalignment") == 0)
            {
                if (strcmp(hoxml->value, "unspecified") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_UNSPECIFIED;
                else if (strcmp(hoxml->value, "topleft") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_TOP_LEFT;
                else if (strcmp(hoxml->value, "top") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_TOP;
                else if (strcmp(hoxml->value, "topright") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_TOP_RIGHT;
                else if (strcmp(hoxml->value, "left") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_LEFT;
                else if (strcmp(hoxml->value, "center") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_CENTER;
                else if (strcmp(hoxml->value, "right") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_RIGHT;
                else if (strcmp(hoxml->value, "bottomleft") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_BOTTOM_LEFT;
                else if (strcmp(hoxml->value, "bottom") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_BOTTOM;
                else if (strcmp(hoxml->value, "bottomright") == 0)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_BOTTOM_RIGHT;
            }
        }
    }
    else if (strcmp(hoxml->tag, "tileoffset") == 0)
    {
        if (state->tileset != NULL)
        {
            if (strcmp(hoxml->attribute, "x") == 0) state->tileset->tileOffsetX = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "y") == 0) state->tileset->tileOffsetY = atoi(hoxml->value);
        }
    }
    else if (strcmp(hoxml->tag, "image") == 0)
    {
        if (state->image != NULL)
        {
            if (strcmp(hoxml->attribute, "source") == 0)
            {
                state->image->source = (char*)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->image->source, hoxml->value);
                RaytmxCachedTextureNode *cachedTexture = LoadCachedTexture(state, hoxml->value);
                if (cachedTexture != NULL) state->image->texture = cachedTexture->texture;
            }
            else if (strcmp(hoxml->attribute, "trans") == 0)
            {
                state->image->trans = GetColorFromHexString(hoxml->value);
                state->image->hasTrans = true;
            }
            else if (strcmp(hoxml->attribute, "width") == 0) state->image->width = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "height") == 0) state->image->height = atoi(hoxml->value);
        }
    }
    else if (strcmp(hoxml->tag, "tile") == 0)
    {
        if (state->tilesetTile != NULL)
        {
            if (strcmp(hoxml->attribute, "id") == 0) state->tilesetTile->id = atoi(hoxml->value);
            else if ((strcmp(hoxml->attribute, "type") == 0) || (strcmp(hoxml->attribute, "class") == 0))
            {
                state->tilesetTile->classString = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tilesetTile->classString, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "x") == 0) state->tilesetTile->x = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "y") == 0) state->tilesetTile->y = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "width") == 0) state->tilesetTile->width = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "height") == 0) state->tilesetTile->height = atoi(hoxml->value);
        }
        else if (state->tileLayer != NULL) {
            if (strcmp(hoxml->attribute, "gid") == 0) {
                const uint32_t rawGid = (uint32_t)strtoul(hoxml->value, NULL, 10);
                AddTileLayerTile(state, rawGid);

                state->tileLayer->tilesLength = rawGid;
            }
        }
    }
    else if (strcmp(hoxml->tag, "frame") == 0)
    {
        if (state->animationFrame != NULL)
        {
            if (strcmp(hoxml->attribute, "tileid") == 0) state->animationFrame->gid = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "duration") == 0)
                state->animationFrame->duration = (float)atoi(hoxml->value) / 1000.0f;
        }
    }
    else if (strcmp(hoxml->tag, "layer") == 0)
    {
        if (state->tileLayer != NULL)
        {

            if (strcmp(hoxml->attribute, "width") == 0) state->tileLayer->width = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "height") == 0) state->tileLayer->height = atoi(hoxml->value);
        }
    }
    else if (strcmp(hoxml->tag, "data") == 0)
    {
        if (state->tileLayer != NULL)
        {
            if (strcmp(hoxml->attribute, "encoding") == 0)
            {
                state->tileLayer->encoding = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tileLayer->encoding, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "compression") == 0)
            {
                state->tileLayer->compression = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->tileLayer->compression, hoxml->value);
            }
        }
        else if (state->image != NULL)
        {

        }
    }
    else if (strcmp(hoxml->tag, "objectgroup") == 0)
    {
        if (state->objectGroup != NULL)
        {

            if (strcmp(hoxml->attribute, "color") == 0)
            {
                state->objectGroup->color = GetColorFromHexString(hoxml->value);
                state->objectGroup->hasColor = true;
            }

            else if (strcmp(hoxml->attribute, "draworder") == 0)
            {
                if (strcmp(hoxml->value, "index") == 0) state->objectGroup->drawOrder = OBJECT_GROUP_DRAW_ORDER_INDEX;
                else if (strcmp(hoxml->value, "topdown") == 0)
                    state->objectGroup->drawOrder = OBJECT_GROUP_DRAW_ORDER_TOP_DOWN;
           }
        }
    }
    else if (strcmp(hoxml->tag, "object") == 0)
    {
        if (state->object != NULL)
        {
            if (strcmp(hoxml->attribute, "id") == 0) state->object->id = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "name") == 0)
            {
                state->object->name = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->object->name, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "type") == 0)
            {
                state->object->typeString = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->object->typeString, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "x") == 0) state->object->x = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "y") == 0) state->object->y = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "width") == 0) state->object->width = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "height") == 0) state->object->height = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "rotation") == 0) state->object->rotation = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "gid") == 0)
            {
                state->object->gid = atoi(hoxml->value);

                state->object->type = OBJECT_TYPE_TILE;
            }
            else if (strcmp(hoxml->attribute, "visible") == 0) state->object->visible = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "template") == 0)
            {
                state->object->templateString = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->object->templateString, hoxml->value);
            }
        }
    }
    else if ((strcmp(hoxml->tag, "polygon") == 0) || (strcmp(hoxml->tag, "polyline") == 0))
    {

        if ((state->object != NULL) && (strcmp(hoxml->attribute, "points") == 0))
        {
            if (state->object->points != NULL)
            {
                TraceLog(LOG_WARNING, "RAYTMX: object \"%s\", has multiple 'points' attributes; points listed in any "
                    "latter 'points' attributes will be dropped", state->object->name);
                return;
            }

            char x[32] = { ZERO_INIT };
            char y[32] = { ZERO_INIT };
            char *terminator = NULL;
            char *comma = NULL;
            char *iter = hoxml->value;
            RaytmxPolyPointNode *pointsRoot = NULL;
            RaytmxPolyPointNode *pointsTail = NULL;
            uint32_t pointsLength = 0;

            Vector2 vertexSum = { 0.0f, 0.0f };
            while (iter != NULL)
            {
                terminator = strstr(iter, " ");
                if (terminator == NULL)
                {

                    terminator = iter + strlen(iter);
                }

                comma = strstr(iter, ",");
                if (comma == NULL)
                {

                    TraceLog(LOG_WARNING, "RAYTMX: The 'points' attribute on line %d has a malformed value; at least "
                        "one point is lost as a result", hoxml->line);
                    break;
                }

                StringCopyN(x, iter, comma - iter);
                x[comma - iter] = '\0';
                iter = comma + 1;
                StringCopyN(y, iter, terminator - iter);
                y[terminator - iter] = '\0';

                RaytmxPolyPointNode *node = (RaytmxPolyPointNode *)MemAllocZero(sizeof(RaytmxPolyPointNode));

                node->point.x = (float)atof(x);
                node->point.y = (float)atof(y);
                vertexSum.x += node->point.x;
                vertexSum.y += node->point.y;
                if (pointsRoot == NULL) pointsRoot = node;
                else pointsTail->next = node;
                pointsTail = node;
                pointsLength += 1;
                iter = (terminator[0] != '\0')? terminator + 1 : NULL;
            }

            if (pointsRoot != NULL)
            {

                pointsLength += 1;

                const bool isPolygon = strcmp(hoxml->tag, "polygon") == 0;
                if (isPolygon)
                {

                    pointsLength += 1;
                }

                Vector2 *points = (Vector2 *)MemAllocZero(sizeof(Vector2)*pointsLength);
                if (isPolygon)
                {

                    points[0].x = vertexSum.x/(pointsLength - 2);
                    points[0].y = vertexSum.y/(pointsLength - 2);
                }

                RaytmxPolyPointNode *nodeIter = pointsRoot;
                uint32_t i = isPolygon? 1 : 0;
                while (nodeIter != NULL)
                {
                    points[i] = nodeIter->point;
                    RaytmxPolyPointNode *parent = nodeIter;
                    nodeIter = nodeIter->next;
                    i += 1;
                    MemFree(parent);
                }

                points[pointsLength - 1].x = points[isPolygon? 1 : 0].x;
                points[pointsLength - 1].y = points[isPolygon? 1 : 0].y;

                state->object->points = points;
                state->object->pointsLength = pointsLength;
                state->object->drawPoints = (Vector2 *)MemAllocZero(sizeof(Vector2)*pointsLength);
            }
        }
    }
    else if (strcmp(hoxml->tag, "text") == 0)
    {
        if ((state->object != NULL) && (state->object->text != NULL))
        {
            if (strcmp(hoxml->attribute, "fontfamily") == 0)
            {
                state->object->text->fontFamily = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->object->text->fontFamily, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "pixelsize") == 0) state->object->text->pixelSize = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "wrap") == 0) state->object->text->wrap = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "color") == 0)
                state->object->text->color = GetColorFromHexString(hoxml->value);
            else if (strcmp(hoxml->attribute, "bold") == 0) state->object->text->bold = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "italic") == 0) state->object->text->italic = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "underline") == 0)
                state->object->text->underline = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "strikeout") == 0)
                state->object->text->strikeOut = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "kerning") == 0) state->object->text->kerning = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "halign") == 0)
            {
                if (strcmp(hoxml->value, "left") == 0) state->object->text->halign = HORIZONTAL_ALIGNMENT_LEFT;
                else if (strcmp(hoxml->value, "center") == 0) state->object->text->halign = HORIZONTAL_ALIGNMENT_CENTER;
                else if (strcmp(hoxml->value, "right") == 0) state->object->text->halign = HORIZONTAL_ALIGNMENT_RIGHT;
                else if (strcmp(hoxml->value, "justify") == 0)
                    state->object->text->halign = HORIZONTAL_ALIGNMENT_JUSTIFY;
            }
            else if (strcmp(hoxml->attribute, "valign") == 0)
            {
                if (strcmp(hoxml->value, "top") == 0) state->object->text->valign = VERTICAL_ALIGNMENT_TOP;
                else if (strcmp(hoxml->value, "center") == 0) state->object->text->valign = VERTICAL_ALIGNMENT_CENTER;
                else if (strcmp(hoxml->value, "bottom") == 0) state->object->text->valign = VERTICAL_ALIGNMENT_BOTTOM;
            }
        }
    }
    else if (strcmp(hoxml->tag, "imagelayer") == 0)
    {
        if (state->imageLayer != NULL)
        {

            if (strcmp(hoxml->attribute, "repeatx") == 0) state->imageLayer->repeatX = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "repeaty") == 0) state->imageLayer->repeatY = atoi(hoxml->value) != 0;
        }
    }

    if ((strcmp(hoxml->tag, "layer") == 0) || (strcmp(hoxml->tag, "objectgroup") == 0) ||
        (strcmp(hoxml->tag, "imagelayer") == 0) || (strcmp(hoxml->tag, "group") == 0))
    {
        if (state->layer != NULL)
        {

            if (strcmp(hoxml->attribute, "id") == 0) state->layer->id = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "name") == 0)
            {
                state->layer->name = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->layer->name, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "class") == 0)
            {
                state->layer->classString = (char *)MemAllocZero((unsigned int)strlen(hoxml->value) + 1);
                StringCopy(state->layer->classString, hoxml->value);
            }
            else if (strcmp(hoxml->attribute, "opacity") == 0) state->layer->opacity = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "visible") == 0) state->layer->visible = atoi(hoxml->value) != 0;
            else if (strcmp(hoxml->attribute, "tintcolor") == 0)
            {
                state->layer->tintColor = GetColorFromHexString(hoxml->value);
                state->layer->hasTintColor = true;
            }
            else if (strcmp(hoxml->attribute, "offsetx") == 0) state->layer->offsetX = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "offsety") == 0) state->layer->offsetY = atoi(hoxml->value);
            else if (strcmp(hoxml->attribute, "parallaxx") == 0) state->layer->parallaxX = atof(hoxml->value);
            else if (strcmp(hoxml->attribute, "parallaxy") == 0) state->layer->parallaxY = atof(hoxml->value);
        }
    }
}

void HandleElementEnd(RaytmxState *state, hoxml_context_t *hoxml)
{
    if ((state == NULL) || (hoxml == NULL)) return;

    if ((strcmp(hoxml->tag, "layer") == 0) || (strcmp(hoxml->tag, "objectgroup") == 0) ||
        (strcmp(hoxml->tag, "imagelayer") == 0) || (strcmp(hoxml->tag, "group") == 0))
    {
        TmxLayer *layer = state->layer;
        if ((layer == NULL) && (state->groupNode != NULL)) layer = &(state->groupNode->layer);

        if (layer != NULL)
        {

            if (layer->name == NULL)
            {

                layer->name = (char *)MemAlloc(1);
                layer->name[0] = '\0';
            }
            if (layer->classString == NULL)
            {

                layer->classString = (char *)MemAlloc(1);
                layer->classString[0] = '\0';
            }
        }
    }

    if (strcmp(hoxml->tag, "properties") == 0)
    {
        if (state->propertiesRoot == NULL) return;

        state->propertiesDepth -= 1;
        if (state->propertiesDepth > 0) return;

        TmxProperty *properties = (TmxProperty *)MemAllocZero(sizeof(TmxProperty)*state->propertiesLength);

        RaytmxPropertyNode *iter = state->propertiesRoot;
        for (uint32_t i = 0; iter != NULL; i++)
        {
            properties[i] = iter->property;
            RaytmxPropertyNode *parent = iter;
            iter = iter->next;
            MemFree(parent);
        }

        if ((state->tilesetTile != NULL) && (state->tilesetTile->properties == NULL))
        {
            state->tilesetTile->properties = properties;
            state->tilesetTile->propertiesLength = state->propertiesLength;
        }

        else if ((state->tileset != NULL) && (state->tileset->properties == NULL))
        {
            state->tileset->properties = properties;
            state->tileset->propertiesLength = state->propertiesLength;
        }
        else if ((state->object != NULL) && (state->object->properties == NULL))
        {
            state->object->properties = properties;
            state->object->propertiesLength = state->propertiesLength;
        }
        else if ((state->layer != NULL) && (state->layer->properties == NULL))
        {
            state->layer->properties = properties;
            state->layer->propertiesLength = state->propertiesLength;
        }
        else
        {
            state->mapProperties = properties;
            state->mapPropertiesLength = state->propertiesLength;
        }

        state->propertiesRoot = NULL;
        state->propertiesTail = NULL;
        state->propertiesLength = 0;
    }
    else if (strcmp(hoxml->tag, "property") == 0)
    {
        if (state->property != NULL)
        {

            switch (state->property->type)
            {
                case PROPERTY_TYPE_STRING:
                default:
                {
                    if (state->property->stringValue == NULL)
                    {
                        if (hoxml->content != NULL)
                        {

                            state->property->stringValue = (char *)MemAlloc((unsigned int)strlen(hoxml->content) + 1);
                            StringCopy(state->property->stringValue, hoxml->content);
                        }
                        else
                        {

                            state->property->stringValue = (char *)MemAlloc(1);
                            state->property->stringValue[0] = '\0';
                        }
                    }
                } break;
                case PROPERTY_TYPE_INT:
                case PROPERTY_TYPE_OBJECT:
                {

                    state->property->intValue = atoi(state->property->stringValue);
                } break;
                case PROPERTY_TYPE_FLOAT:
                {

                    state->property->floatValue = (float)atof(state->property->stringValue);
                } break;
                case PROPERTY_TYPE_BOOL:
                {

                    if ((state->property->stringValue == NULL) || (strcmp(state->property->stringValue, "true") != 0))
                        state->property->boolValue = false;
                    else state->property->boolValue = true;
                } break;
                case PROPERTY_TYPE_COLOR:
                {

                    if (state->property->stringValue == NULL) state->property->colorValue = BLANK;
                    else state->property->colorValue = GetColorFromHexString(state->property->stringValue);
                } break;
                case PROPERTY_TYPE_FILE:
                {

                    if (state->property->stringValue == NULL)
                    {
                        state->property->stringValue = (char *)MemAlloc(2);
                        state->property->stringValue[0] = '.';
                        state->property->stringValue[1] = '\0';
                    }
                } break;
            }

            if ((state->property->type != PROPERTY_TYPE_STRING) && (state->property->type != PROPERTY_TYPE_FILE) &&
                (state->property->stringValue != NULL))
            {

                MemFree(state->property->stringValue);
                state->property->stringValue = NULL;
            }
        }
        state->property = NULL;
    }
    else if (strcmp(hoxml->tag, "tileset") == 0)
    {
        if (state->tileset != NULL)
        {

            if (state->tileset->name == NULL)
            {

                state->tileset->name = (char *)MemAlloc(1);
                state->tileset->name[0] = '\0';
            }

            if (state->tileset->classString == NULL)
            {

                state->tileset->classString = (char *)MemAlloc(1);
                state->tileset->classString[0] = '\0';
            }

            if (state->tileset->objectAlignment == OBJECT_ALIGNMENT_UNSPECIFIED)
            {

                if (state->mapOrientation == ORIENTATION_ORTHOGONAL)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_BOTTOM_LEFT;
                else if (state->mapOrientation == ORIENTATION_ISOMETRIC)
                    state->tileset->objectAlignment = OBJECT_ALIGNMENT_BOTTOM;
            }

            if (state->tilesetTilesRoot != NULL)
            {

                TmxTilesetTile *tiles =
                    (TmxTilesetTile *)MemAllocZero(sizeof(TmxTilesetTile)*state->tilesetTilesLength);

                RaytmxTilesetTileNode *iter = state->tilesetTilesRoot;
                for (uint32_t i = 0; (i < state->tilesetTilesLength) && (iter != NULL); i++)
                {
                    tiles[i] = iter->tile;
                    RaytmxTilesetTileNode *parent = iter;
                    iter = iter->next;
                    MemFree(parent);
                }

                state->tileset->tiles = tiles;
                state->tileset->tilesLength = state->tilesetTilesLength;

                state->tilesetTilesRoot = NULL;
                state->tilesetTilesTail = NULL;
                state->tilesetTilesLength = 0;
            }
        }
        state->tileset = NULL;
    }
    else if (strcmp(hoxml->tag, "image") == 0) state->image = NULL;
    else if (strcmp(hoxml->tag, "animation") == 0)
    {
        if ((state->tilesetTile != NULL) && state->tilesetTile->hasAnimation)
        {
            if (state->animationFramesRoot == NULL) return;

            TmxAnimationFrame *frames =
                (TmxAnimationFrame *)MemAllocZero(sizeof(TmxAnimationFrame)*state->animationFramesLength);

            RaytmxAnimationFrameNode *iter = state->animationFramesRoot;
            for (uint32_t i = 0; iter != NULL; i++)
            {
                frames[i] = iter->frame;
                RaytmxAnimationFrameNode *parent = iter;
                iter = iter->next;
                MemFree(parent);
            }

            state->tilesetTile->animation.frames = frames;
            state->tilesetTile->animation.framesLength = state->animationFramesLength;

            state->animationFramesRoot = NULL;
            state->animationFramesTail = NULL;
            state->animationFramesLength = 0;
        }
    }
    else if (strcmp(hoxml->tag, "frame") == 0) state->animationFrame = NULL;
    else if (strcmp(hoxml->tag, "layer") == 0)
    {
        if (state->tileLayer != NULL)
        {

            if ((state->layerTilesRoot != NULL) && (state->tileLayer->tiles != NULL))
            {
                TraceLog(LOG_WARNING, "RAYTMX: layer \"%s\" has more than one source of tile data - the latter tiles "
                    "for this layer will be dropped", state->layer->name);

                RaytmxTileLayerTileNode *iter = state->layerTilesRoot;
                while (iter != NULL)
                {
                    RaytmxTileLayerTileNode *parent = iter;
                    iter = iter->next;
                    MemFree(parent);
                }
            }
            else
            {

                uint32_t *tiles = (uint32_t *)MemAllocZero(sizeof(uint32_t)*state->layerTilesLength);

                RaytmxTileLayerTileNode *iter = state->layerTilesRoot;
                for (uint32_t i = 0;  iter != NULL; i++)
                {
                    tiles[i] = iter->gid;
                    RaytmxTileLayerTileNode *parent = iter;
                    iter = iter->next;
                    MemFree(parent);
                }

                state->tileLayer->tiles = tiles;
                state->tileLayer->tilesLength = state->layerTilesLength;
            }

            state->layerTilesRoot = NULL;
            state->layerTilesTail = NULL;
            state->layerTilesLength = 0;
        }
        state->tileLayer = NULL;
        state->layer = NULL;
    }
    else if (strcmp(hoxml->tag, "tile") == 0)
    {
        if (state->tilesetTile != NULL)
        {

            if (state->tilesetTile->classString == NULL)
            {

                state->tilesetTile->classString = (char *)MemAlloc(1);
                state->tilesetTile->classString[0] = '\0';
            }

            if (state->tilesetTile->hasImage)
            {

                if (state->tilesetTile->width == 0) state->tilesetTile->width = state->tilesetTile->image.width;
                if (state->tilesetTile->height == 0) state->tilesetTile->height = state->tilesetTile->image.height;
            }
            state->tilesetTile = NULL;
        }
        else if (state->tileLayer != NULL)
        {
            if (state->tileLayer->tilesLength == 0)
            {

                AddTileLayerTile(state, 0);
            }
        }
    }
    else if (strcmp(hoxml->tag, "data") == 0)
    {
        if (state->image != NULL)
        {

        }
        else if ((state->tileLayer != NULL) && (state->tileLayer->tiles != NULL))
        {
            TraceLog(LOG_WARNING, "RAYTMX: layer \"%s\" has more than one source of tile data - the latter tiles for "
                "this layer will be dropped", state->layer->name);
        }
        else if ((state->tileLayer != NULL) && (state->tileLayer->encoding != NULL))
        {
            RaytmxTileLayerTileNode *tiles = NULL;

            if (strcmp(state->tileLayer->encoding, "base64") == 0)
            {

                char *encodedStart = hoxml->content;
                while (isspace(*encodedStart)) encodedStart++;
                char *encodedEnd = encodedStart + strlen(encodedStart) - 1;
                while ((encodedEnd > encodedStart) && isspace(*encodedEnd)) encodedEnd--;

                const size_t length = (size_t)(encodedEnd - encodedStart + 1);
                char *base64 = (char *)MemAllocZero((unsigned int)length + 1);
                StringCopyN(base64, encodedStart, length);

                int decodedLength = 0;
#if RAYLIB_VERSION_MAJOR >= 6

                unsigned char *decoded = DecodeDataBase64(base64, &decodedLength);
#else

                unsigned char *decoded = DecodeDataBase64((const unsigned char *)base64, &decodedLength);
#endif
                MemFree(base64);
                if (decoded != NULL)
                {
                    if (state->tileLayer->compression == NULL)
                    {

                        uint32_t *iter = (uint32_t *)decoded;
                        for (int i = 0; i < decodedLength/4; i++)
                        {
                            AddTileLayerTile(state, *iter);
                            iter += 1;
                        }
                    }
                    else
                    {
                        if ((strcmp(state->tileLayer->compression, "gzip") == 0) ||
                            (strcmp(state->tileLayer->compression, "zlib") == 0))
                        {
                            unsigned char *postHeaderDecoded = NULL;
                            if (strcmp(state->tileLayer->compression, "gzip") == 0)
                            {

                                if ((decoded[0] == 0x1F) && (decoded[1] == 0x8B) && (decoded[2] == 0x08))
                                {

                                    postHeaderDecoded = decoded + 10;
                                }
                                else
                                {
                                    TraceLog(LOG_ERROR, "RAYTMX: Layer \"%s\" uses GZIP compression but the stream's "
                                        "header doesn't indicate DEFLATE compression", state->layer->name);
                                }
                            }
                            else
                            {

                                if (decoded[0] == 0x78)
                                {

                                    postHeaderDecoded = decoded + 2;
                                }
                                else
                                {
                                    TraceLog(LOG_ERROR, "RAYTMX: Layer \"%s\" uses ZLIB compression but the stream's "
                                        "header doesn't indicate DEFLATE compression", state->layer->name);
                                }
                            }

                            if (postHeaderDecoded != NULL)
                            {

                                int decompressedLength = 0;
                                unsigned char *decompressed = DecompressData(postHeaderDecoded, decodedLength,
                                    &decompressedLength);
                                if ((decompressed != NULL) && (decompressedLength > 0))
                                {
                                    uint32_t *iter = (uint32_t *)decompressed;
                                    for (int i = 0; i < decompressedLength/4; i++)
                                    {
                                        AddTileLayerTile(state, *iter);
                                        iter += 1;
                                    }
                                    MemFree(decompressed);
                                }
                                else
                                {
                                    TraceLog(LOG_ERROR, "RAYTMX: Layer \"%s\" compressed with \"%s\" cannot be parsed "
                                        "because DEFLATE decompression failed - either raylib was not built with "
                                        "SUPPORT_COMPRESSION_API or memory allocation failed", state->layer->name,
                                        state->tileLayer->compression);
                                }
                            }
                        }
                        else
                        {
                            TraceLog(LOG_ERROR, "RAYTMX: Layer \"%s\" cannot be parsed because the compression method "
                                "\"%s\" is unsupported", state->layer->name, state->tileLayer->compression);
                        }
                    }
                    MemFree(decoded);
                }
                else TraceLog(LOG_ERROR, "RAYTMX: Unable to decode Base64 data for layer \"%s\"", state->layer->name);
            }
            else if (strcmp(state->tileLayer->encoding, "csv") == 0)
            {

                char valueStr[16] = { ZERO_INIT };
                char *iter = hoxml->content;
                while ((iter != NULL) && (*iter != '\0'))
                {
                    memset(valueStr, '\0', 16);

                    for (int i = 0; (*iter != ',') && (*iter != '\0'); i++)
                    {
                        memcpy(valueStr + i, iter, 1);
                        iter++;
                    }

                    if (*iter == ',') iter++;

                    AddTileLayerTile(state, (uint32_t)strtoul(valueStr, NULL, 10));
                }
            }

            if (tiles != NULL)
            {
                uint32_t *tiles = (uint32_t *)MemAllocZero(sizeof(uint32_t)*state->layerTilesLength);

                RaytmxTileLayerTileNode *layerTilesIter = state->layerTilesRoot;
                for (uint32_t i = 0; (i < state->layerTilesLength) && (layerTilesIter != NULL); i++)
                {
                    tiles[i] = layerTilesIter->gid;
                    RaytmxTileLayerTileNode *layerTilesTemp = layerTilesIter;
                    layerTilesIter = layerTilesIter->next;
                    MemFree(layerTilesTemp);
                }

                state->tileLayer->tiles = tiles;
                state->tileLayer->tilesLength = state->layerTilesLength;

                state->layerTilesRoot = NULL;
                state->layerTilesTail = NULL;
                state->layerTilesLength = 0;
            }
        }
    }
    else if (strcmp(hoxml->tag, "objectgroup") == 0)
    {
        if (state->objectGroup != NULL)
        {
            if (state->objectsRoot == NULL) return;

            TmxObject *objects = (TmxObject *)MemAllocZero(sizeof(TmxObject)*state->objectsLength);
            uint32_t *ySortedObjects = (uint32_t *)MemAllocZero(sizeof(uint32_t)*state->objectsLength);

            RaytmxObjectNode *objectsIter = state->objectsRoot;
            RaytmxObjectNode *objectsTemp = NULL;
            RaytmxObjectSortingNode *sortingRoot = NULL;
            RaytmxObjectSortingNode *sortingIter = NULL;
            RaytmxObjectSortingNode *sortingTemp = NULL;
            RaytmxObjectSortingNode *newSortingNode = NULL;
            for (uint32_t i = 0; (i < state->objectsLength) && (objectsIter != NULL); i++)
            {
                objects[i] = objectsIter->object;

                newSortingNode = (RaytmxObjectSortingNode *)MemAllocZero(sizeof(RaytmxObjectSortingNode));
                newSortingNode->y = objects[i].y;
                newSortingNode->index = i;
                if (sortingRoot == NULL) sortingRoot = newSortingNode;
                else if (sortingRoot->y >= newSortingNode->y)
                {
                    newSortingNode->next = sortingRoot;
                    sortingRoot = newSortingNode;
                }
                else
                {
                    sortingIter = sortingRoot;
                    while ((sortingIter->next != NULL) && (newSortingNode->y > sortingIter->next->y))
                        sortingIter = sortingIter->next;
                    newSortingNode->next = sortingIter->next;
                    sortingIter->next = newSortingNode;
                }

                objectsTemp = objectsIter;
                objectsIter = objectsIter->next;
                MemFree(objectsTemp);
            }

            sortingIter = sortingRoot;
            for (uint32_t i = 0; sortingIter != NULL; i++)
            {
                ySortedObjects[i] = sortingIter->index;
                sortingTemp = sortingIter;
                sortingIter = sortingIter->next;
                MemFree(sortingTemp);
            }

            state->objectGroup->objects = objects;
            state->objectGroup->objectsLength = state->objectsLength;
            state->objectGroup->ySortedObjects = ySortedObjects;

            state->objectsRoot = NULL;
            state->objectsTail = NULL;
            state->objectsLength = 0;
        }
        state->objectGroup = NULL;
        state->layer = NULL;
    }
    else if (strcmp(hoxml->tag, "object") == 0)
    {
        if (state->object != NULL)
        {

            if (state->object->name == NULL)
            {

                state->object->name = (char *)MemAlloc(1);
                state->object->name[0] = '\0';
            }

            if (state->object->typeString == NULL)
            {

                state->object->typeString = (char *)MemAlloc(1);
                state->object->typeString[0] = '\0';
            }

            if (state->object->templateString != NULL)
            {

                RaytmxCachedTemplateNode *cachedTemplate = LoadCachedTemplate(state, state->object->templateString);
                if (cachedTemplate != NULL)
                {
                    const RaytmxObjectTemplate objectTemplate = cachedTemplate->objectTemplate;

                    if ((objectTemplate.object.name != NULL) && (state->object->name == NULL))
                    {
                        state->object->name =
                            (char *)MemAllocZero((unsigned int)strlen(objectTemplate.object.name) + 1);
                        StringCopy(state->object->name, objectTemplate.object.name);
                    }

                    if ((objectTemplate.object.typeString != NULL) && (state->object->typeString != NULL))
                    {
                        state->object->typeString =
                            (char *)MemAllocZero((unsigned int)strlen(objectTemplate.object.typeString) + 1);
                        StringCopy(state->object->typeString, objectTemplate.object.typeString);
                    }

                    if ((objectTemplate.object.x != 0.0) && (state->object->x == 0.0))
                        state->object->x = objectTemplate.object.x;
                    if ((objectTemplate.object.y != 0.0) && (state->object->y == 0.0))
                        state->object->y = objectTemplate.object.y;
                    if ((objectTemplate.object.width != 0.0) && (state->object->width == 0.0))
                        state->object->width = objectTemplate.object.width;
                    if ((objectTemplate.object.height != 0.0) && (state->object->height == 0.0))
                        state->object->height = objectTemplate.object.height;
                    if ((objectTemplate.object.rotation != 0.0) && (state->object->rotation == 0.0))
                        state->object->rotation = objectTemplate.object.rotation;
                    if ((objectTemplate.object.gid != 0) && (state->object->gid == 0))
                        state->object->gid = objectTemplate.object.gid;
                    if (!objectTemplate.object.visible && state->object->visible) state->object->visible = false;

                    if (objectTemplate.object.properties != NULL)
                    {

                        if (state->object->properties == NULL)
                        {

                            state->object->properties = objectTemplate.object.properties;
                            state->object->propertiesLength = objectTemplate.object.propertiesLength;
                        }
                        else
                        {

                            RaytmxPropertyNode *propertiesRoot = NULL;
                            RaytmxPropertyNode *propertiesTail = NULL;
                            RaytmxPropertyNode *node = NULL;
                            uint32_t propertiesLength = 0;

                            for (uint32_t i = 0; i < state->object->propertiesLength; i++)
                            {
                                node = (RaytmxPropertyNode *)MemAllocZero(sizeof(RaytmxPropertyNode));
                                node->property = state->object->properties[i];
                                if (propertiesRoot == NULL) propertiesRoot = node;
                                else propertiesTail->next = node;
                                propertiesTail = node;
                                propertiesLength += 1;
                            }

                            for (uint32_t i = 0; i < objectTemplate.object.propertiesLength; i++)
                            {
                                RaytmxPropertyNode *propertiesIter = propertiesRoot;
                                bool isNew = true;
                                while (propertiesIter != NULL)
                                {
                                    if (strcmp(objectTemplate.object.properties[i].name,
                                        propertiesIter->property.name) == 0)
                                    {
                                        isNew = false;
                                        break;
                                    }
                                    propertiesIter = propertiesIter->next;
                                }

                                if (isNew)
                                {
                                    node = (RaytmxPropertyNode *)MemAllocZero(sizeof(RaytmxPropertyNode));
                                    node->property = objectTemplate.object.properties[i];
                                    if (propertiesRoot == NULL) propertiesRoot = node;
                                    else propertiesTail->next = node;
                                    propertiesTail = node;
                                    propertiesLength += 1;
                                }
                            }

                            MemFree(state->object->properties);

                            state->object->properties =
                                (TmxProperty *)MemAllocZero(sizeof(TmxProperty)*propertiesLength);
                            state->object->propertiesLength = propertiesLength;

                            RaytmxPropertyNode *propertiesIter = propertiesRoot;
                            for (uint32_t i = 0; (i < propertiesLength) && (propertiesIter != NULL); i++)
                            {
                                state->object->properties[i] = propertiesIter->property;
                                RaytmxPropertyNode *propertiesTemp = propertiesIter;
                                propertiesIter = propertiesIter->next;
                                MemFree(propertiesTemp);
                            }
                        }
                    }
                }
                else TraceLog(LOG_WARNING, "RAYTMX: Unable to apply template to object ID %u", state->object->id);
            }

            switch (state->object->type)
            {
                case OBJECT_TYPE_RECTANGLE:
                case OBJECT_TYPE_ELLIPSE:
                case OBJECT_TYPE_TEXT:
                {
                    state->object->aabb.x = (float)state->object->x;
                    state->object->aabb.y = (float)state->object->y;
                    state->object->aabb.width = (float)state->object->width;
                    state->object->aabb.height = (float)state->object->height;
                } break;
                case OBJECT_TYPE_POINT:
                {
                    state->object->aabb.x = (float)state->object->x;
                    state->object->aabb.y = (float)state->object->y;
                    state->object->aabb.width = 0.0f;
                    state->object->aabb.height = 0.0f;
                } break;
                case OBJECT_TYPE_POLYGON:
                case OBJECT_TYPE_POLYLINE:
                {
                    float minX = INFINITY;
                    float maxX = -INFINITY;
                    float minY = INFINITY;
                    float maxY = -INFINITY;
                    for (uint32_t i = 1; i < state->object->pointsLength; i++)
                    {
                        if (state->object->points[i].x < minX) minX = state->object->points[i].x;
                        if (state->object->points[i].x > maxX) maxX = state->object->points[i].x;
                        if (state->object->points[i].y < minY) minY = state->object->points[i].y;
                        if (state->object->points[i].y > maxY) maxY = state->object->points[i].y;
                    }

                    state->object->aabb.x = minX + (float)state->object->x;
                    state->object->aabb.y = minY + (float)state->object->y;
                    state->object->aabb.width = maxX - minX;
                    state->object->aabb.height = maxY - minY;
                } break;
                case OBJECT_TYPE_TILE:

                break;
            }
        }
        state->object = NULL;
    }
    else if (strcmp(hoxml->tag, "text") == 0)
    {

        if ((state->object != NULL) && (state->object->text != NULL))
        {
            TmxObject *object = state->object;
            TmxText *objectText = object->text;

            if (hoxml->content != NULL)
            {
                objectText->content = (char *)MemAllocZero((unsigned int)strlen(hoxml->content) + 1);
                StringCopy(objectText->content, hoxml->content);
            }

            if (objectText->fontFamily == NULL)
            {

                objectText->fontFamily = (char *)MemAllocZero((unsigned int)strlen("sans-serif") + 1);
                StringCopy(objectText->fontFamily, "sans-serif");
            }

            if (objectText->content != NULL)
            {
                RaytmxTextLineNode *linesRoot = NULL;
                RaytmxTextLineNode *linesTail = NULL;
                uint32_t linesLength = 0;

                const Font font = GetFontDefault();
                const float spacing = objectText->kerning? 1.0f : 0.0f;

                const unsigned int bufferLength = (unsigned int)strlen(objectText->content) + 1;

                char *testingBuffer = (char *)MemAllocZero(bufferLength);

                char *validBuffer = (char *)MemAllocZero(bufferLength);

                char *delimitedBuffer = (char *)MemAllocZero(bufferLength);
                bool isDelimited = false;

                char *start = objectText->content;
                char *end = start;
                char *validEnd = start;
                char *delimitedEnd = start;

                while ((*end != '\0') &&
                        (object->y + (objectText->pixelSize*(linesLength + 1)) <= object->y + object->height))
                {
                    end++;
                    const int length = (int)(end - start);
                    if (length <= 0) continue;

                    StringCopyN(testingBuffer, start, length);

                    for (char *i = testingBuffer + length - 1; (i > testingBuffer) && isspace(*i); i--) *i = '\0';

                    const Vector2 textSize = MeasureTextEx(font, testingBuffer, (float)objectText->pixelSize, spacing);

                    if (textSize.x <= object->width)
                    {

                        validEnd = end;
                        StringCopy(validBuffer, testingBuffer);

                        if (isspace(*end) && !isspace(*(end - 1)))
                        {

                            isDelimited = true;
                            delimitedEnd = end;
                            StringCopy(delimitedBuffer, validBuffer);
                        }
                    }

                    if ((textSize.x > object->width) || (*end == '\0'))
                    {
                        char *sourceBuffer = NULL;
                        if ((*end == '\0') || !isDelimited)
                        {

                            sourceBuffer = validBuffer;
                            start = validEnd;
                        }
                        else
                        {

                            sourceBuffer = delimitedBuffer;
                            start = delimitedEnd;

                            while (isspace(*start) && (*start != '\0')) start++;
                        }

                        end = start;

                        TmxTextLine line = { ZERO_INIT };
                        line.content = (char *)MemAllocZero((unsigned int)strlen(sourceBuffer) + 1);
                        StringCopy(line.content, sourceBuffer);
                        line.font = font;
                        line.spacing = spacing;

                        RaytmxTextLineNode *node = (RaytmxTextLineNode *)MemAllocZero(sizeof(RaytmxTextLineNode));
                        node->line = line;
                        if (linesRoot == NULL) linesRoot = node;
                        else linesTail->next = node;
                        linesTail = node;
                        linesLength += 1;

                        memset(testingBuffer, '\0', bufferLength);
                        memset(validBuffer, '\0', bufferLength);
                        memset(delimitedBuffer, '\0', bufferLength);
                        isDelimited = false;

                        if (!objectText->wrap)
                        {

                            break;
                        }
                    }
                }

                MemFree(testingBuffer);
                MemFree(validBuffer);
                MemFree(delimitedBuffer);

                if (linesRoot != NULL)
                {

                    TmxTextLine *lines = (TmxTextLine *)MemAllocZero(sizeof(TmxTextLine)*linesLength);

                    RaytmxTextLineNode *iter = linesRoot;
                    for (uint32_t i = 0; (i < linesLength) && (iter != NULL); i++)
                    {
                        lines[i] = iter->line;
                        Vector2 textSize = MeasureTextEx(font, lines[i].content, (float)objectText->pixelSize,
                            lines[i].spacing);

                        if (objectText->halign == HORIZONTAL_ALIGNMENT_RIGHT)
                            lines[i].position.x = (float)(object->x + object->width) - textSize.x;
                        else if (objectText->halign == HORIZONTAL_ALIGNMENT_CENTER)
                            lines[i].position.x = (float)(object->x + (object->width/2.0)) - (textSize.x/2.0f);
                        else if (objectText->halign == HORIZONTAL_ALIGNMENT_JUSTIFY)
                        {

                            lines[i].position.x = (float)object->x;

                            uint32_t numSpaces = 0;
                            for (uint32_t j = 0; lines[i].content[j] != '\0'; j++)
                            {
                                if (isspace(lines[i].content[j])) numSpaces++;
                            }
                            size_t contentLength = strlen(lines[i].content);
                            if (numSpaces > 0)
                            {

                                const Vector2 originalTextSize = textSize;
                                textSize = MeasureTextEx(font, " ", (float)objectText->pixelSize, lines[i].spacing);

                                const float idealNumAdditionalSpaces =
                                    ((float)object->width - originalTextSize.x)/textSize.x;
                                const uint32_t numSpacesToAddPer =
                                    (uint32_t)floor((idealNumAdditionalSpaces - (float)numSpaces)/(float)numSpaces);

                                const size_t justifiedLength = contentLength + (numSpacesToAddPer*numSpaces);
                                char *justifiedContent = (char *)MemAllocZero((unsigned int)justifiedLength + 1);
                                uint32_t sourceIndex = 0;
                                uint32_t destinationIndex = 0;
                                while ((lines[i].content[sourceIndex] != '\0') &&
                                    (destinationIndex <= justifiedLength) && (sourceIndex < contentLength))
                                {
                                    justifiedContent[destinationIndex++] = lines[i].content[sourceIndex];

                                    if ((sourceIndex < contentLength) && !isspace(lines[i].content[sourceIndex]) &&
                                        isspace(lines[i].content[sourceIndex + 1]))
                                    {

                                        for (uint32_t j = 0; j < numSpacesToAddPer; j++)
                                        {
                                            justifiedContent[destinationIndex++] = ' ';
                                        }
                                    }
                                    sourceIndex++;
                                }

                                MemFree(lines[i].content);
                                lines[i].content = justifiedContent;
                                contentLength = justifiedLength;
                            }

                            textSize = MeasureTextEx(font, lines[i].content, (float)objectText->pixelSize, 0.0f);
                            lines[i].spacing = (float)((object->width - textSize.x)/(double)(contentLength - 1));
                        }
                        else
                            lines[i].position.x = (float)object->x;

                        if (objectText->valign == VERTICAL_ALIGNMENT_BOTTOM)
                        {
                            lines[i].position.y = (float)(object->y + object->height) -
                                (float)(objectText->pixelSize*(i + 1));
                        }
                        else if (objectText->valign == VERTICAL_ALIGNMENT_CENTER)
                        {
                            const float totalLineHeight = (float)(objectText->pixelSize*linesLength);
                            lines[i].position.y = (float)object->y +
                                ((float)object->height/2.0f) +
                                (totalLineHeight/2.0f) -
                                (float)(objectText->pixelSize*(i + 1));
                        }
                        else
                            lines[i].position.y = (float)object->y + (float)(objectText->pixelSize*i);

                        RaytmxTextLineNode *parent = iter;
                        iter = iter->next;
                        MemFree(parent);
                    }

                    objectText->lines = lines;
                    objectText->linesLength = linesLength;
                }
            }
        }
    }
    else if (strcmp(hoxml->tag, "imagelayer") == 0)
    {
        state->imageLayer = NULL;
        state->layer = NULL;
    }
    else if (strcmp(hoxml->tag, "group") == 0)
    {

        if (state->groupNode != NULL) state->groupNode = state->groupNode->parent;
    }
}

void FreeStateLayers(RaytmxLayerNode *layers)
{
    if (layers == NULL) return;

    RaytmxLayerNode *layersIter = layers;
    RaytmxLayerNode *layersTemp = NULL;
    while (layersIter != NULL)
    {

        FreeStateLayers(layersIter->childrenRoot);

        layersTemp = layersIter;
        layersIter = layersIter->next;
        MemFree(layersTemp);
    }
}

void FreeState(RaytmxState *state)
{
    if (state == NULL) return;

    RaytmxCachedTextureNode *cachedTextureIter = state->texturesRoot;
    RaytmxCachedTextureNode *cachedTextureTemp = NULL;
    while (cachedTextureIter != NULL)
    {
        cachedTextureTemp = cachedTextureIter;
        cachedTextureIter = cachedTextureIter->next;
        if (cachedTextureTemp->fileName != NULL) MemFree(cachedTextureTemp->fileName);
        MemFree(cachedTextureTemp);
    }
    state->texturesRoot = NULL;

    RaytmxCachedTemplateNode *cachedTemplateIter = state->templatesRoot;
    RaytmxCachedTemplateNode *cachedTemplateTemp = NULL;
    while (cachedTemplateIter != NULL)
    {
        cachedTemplateTemp = cachedTemplateIter;
        cachedTemplateIter = cachedTemplateIter->next;
        FreeObject(cachedTemplateTemp->objectTemplate.object);
        if (cachedTemplateTemp->fileName != NULL) MemFree(cachedTemplateTemp->fileName);
        MemFree(cachedTemplateTemp);
    }
    state->templatesRoot = NULL;

    state->property = NULL;
    state->tileset = NULL;
    state->image = NULL;
    state->tilesetTile = NULL;
    state->animationFrame = NULL;

    state->layer = NULL;
    state->tileLayer = NULL;
    state->objectGroup = NULL;
    state->imageLayer = NULL;
    state->object = NULL;

    RaytmxPropertyNode *propertiesIter = state->propertiesRoot;
    RaytmxPropertyNode *propertiesTemp = NULL;
    while (propertiesIter != NULL)
    {
        propertiesTemp = propertiesIter;
        propertiesIter = propertiesIter->next;
        MemFree(propertiesTemp);
    }

    state->propertiesRoot = NULL;
    state->propertiesTail = NULL;
    state->propertiesLength = 0;

    RaytmxTilesetNode *tilesetsIter = state->tilesetsRoot;
    RaytmxTilesetNode *tilesetsTemp = NULL;
    while (tilesetsIter != NULL)
    {
        tilesetsTemp = tilesetsIter;
        tilesetsIter = tilesetsIter->next;
        MemFree(tilesetsTemp);
    }

    state->tilesetsRoot = NULL;
    state->tilesetsTail = NULL;
    state->tilesetsLength = 0;

    RaytmxTilesetTileNode *tilesetTilesIter = state->tilesetTilesRoot;
    RaytmxTilesetTileNode *tilesetTilesTemp = NULL;
    while (tilesetTilesIter != NULL)
    {
        tilesetTilesTemp = tilesetTilesIter;
        tilesetTilesIter = tilesetTilesIter->next;
        MemFree(tilesetTilesTemp);
    }

    state->tilesetTilesRoot = NULL;
    state->tilesetTilesTail = NULL;
    state->tilesetTilesLength = 0;

    RaytmxAnimationFrameNode *animationFramesIter = state->animationFramesRoot;
    RaytmxAnimationFrameNode *animationFramesTemp = NULL;
    while (animationFramesIter != NULL)
    {
        animationFramesTemp = animationFramesIter;
        animationFramesIter = animationFramesIter->next;
        MemFree(animationFramesTemp);
    }

    state->animationFramesRoot = NULL;
    state->animationFramesTail = NULL;
    state->animationFramesLength = 0;

    FreeStateLayers(state->layersRoot);

    state->layersRoot = NULL;
    state->layersTail = NULL;
    state->layersLength = 0;

    RaytmxTileLayerTileNode *layerTilesIter = state->layerTilesRoot;
    RaytmxTileLayerTileNode *layerTilesTemp = NULL;
    while (layerTilesIter != NULL)
    {
        layerTilesTemp = layerTilesIter;
        layerTilesIter = layerTilesIter->next;
        MemFree(layerTilesTemp);
    }

    state->layerTilesRoot = NULL;
    state->layerTilesTail = NULL;
    state->layerTilesLength = 0;

    RaytmxObjectNode *objectsIter = state->objectsRoot;
    RaytmxObjectNode *objectsTemp = NULL;
    while (objectsIter != NULL)
    {
        objectsTemp = objectsIter;
        objectsIter = objectsIter->next;
        MemFree(objectsTemp);
    }

    state->objectsRoot = NULL;
    state->objectsTail = NULL;
    state->objectsLength = 0;
}

inline void FreeString(char *str)
{
    if (str != NULL) MemFree(str);
}

void FreeTileset(TmxTileset tileset)
{
    FreeString(tileset.source);
    FreeString(tileset.name);
    FreeString(tileset.classString);

    if (tileset.hasImage)
    {
        FreeString(tileset.image.source);
        UnloadTexture(tileset.image.texture);
    }

    if (tileset.properties != NULL)
    {
        for (uint32_t i = 0; i < tileset.propertiesLength; i++) FreeProperty(tileset.properties[i]);
        MemFree(tileset.properties);
    }

    for (uint32_t i = 0; i < tileset.tilesLength; i++)
    {
        TmxTilesetTile tile = tileset.tiles[i];

        FreeString(tile.classString);
        if (tile.hasImage)
        {
            FreeString(tile.image.source);
            UnloadTexture(tile.image.texture);
            if (tile.properties != NULL)
            {
                for (uint32_t j = 0; j < tile.propertiesLength; j++) FreeProperty(tile.properties[j]);
                MemFree(tile.properties);
            }
        }

        if (tile.animation.frames != NULL) MemFree(tile.animation.frames);
    }
}

void FreeProperty(TmxProperty property)
{
    FreeString(property.name);
    FreeString(property.stringValue);
}

void FreeLayer(TmxLayer layer)
{
    FreeString(layer.name);
    FreeString(layer.classString);

    if (layer.properties != NULL)
    {
        for (uint32_t i = 0; i < layer.propertiesLength; i++) FreeProperty(layer.properties[i]);
        MemFree(layer.properties);
    }

    switch (layer.type)
    {
        case LAYER_TYPE_TILE_LAYER:
        {
            FreeString(layer.exact.tileLayer.encoding);
            FreeString(layer.exact.tileLayer.compression);
            MemFree(layer.exact.tileLayer.tiles);
        } break;
        case LAYER_TYPE_OBJECT_GROUP:
        {
            for (uint32_t i = 0; i < layer.exact.objectGroup.objectsLength; i++)
            {
                FreeObject(layer.exact.objectGroup.objects[i]);
            }
            MemFree(layer.exact.objectGroup.objects);
        } break;
        case LAYER_TYPE_IMAGE_LAYER:
        {
            if (layer.exact.imageLayer.hasImage) UnloadTexture(layer.exact.imageLayer.image.texture);
        } break;
        case LAYER_TYPE_GROUP: break;
    }

    for (uint32_t i = 0; i < layer.layersLength; i++) FreeLayer(layer.layers[i]);
}

void FreeObject(TmxObject object)
{
    FreeString(object.name);
    FreeString(object.typeString);
    FreeString(object.templateString);

    if (object.points != NULL) MemFree(object.points);

    if (object.text != NULL)
    {
        if (object.text->lines != NULL)
        {
            for (uint32_t i = 0; i < object.text->linesLength; i++) FreeString(object.text->lines[i].content);
            MemFree(object.text->lines);
        }

        MemFree(object.text);
    }
}

#define SIGN(x) ((x < 0)? -1 : +1)

bool IterateTileLayer(const TmxMap *map, const TmxTileLayer *layer, uint32_t *rawGid, TmxTile *tile,
    Rectangle *tileRect)
{

    static const TmxTileLayer *currentLayer = NULL;
    static int fromX = 0;
    static int fromY = 0;
    static int toX = 0;
    static int toY = 0;
    static int currentX = 0;
    static int currentY = 0;

    if ((map == NULL) || (map->width == 0) || (map->height == 0) || (map->tileWidth == 0) || (map->tileHeight == 0) ||
        (layer == NULL) || (layer->tilesLength == 0))
    {
        currentLayer = NULL;
        return false;
    }

    if (currentLayer != layer)
    {
        currentLayer = layer;

        switch (map->renderOrder)
        {
            case RENDER_ORDER_RIGHT_DOWN:
            {

                fromX = 0;
                fromY = 0;
                toX = (int)map->width - 1;
                toY = (int)map->height - 1;
            } break;
            case RENDER_ORDER_RIGHT_UP:
            {

                fromX = 0;
                fromY = (int)map->height - 1;
                toX = (int)map->width - 1;
                toY = 0;
            } break;
            case RENDER_ORDER_LEFT_DOWN:
            {

                fromX = (int)map->width - 1;
                fromY = 0;
                toX = 0;
                toY = (int)map->height - 1;
            } break;
            case RENDER_ORDER_LEFT_UP:
            {

                fromX = (int)map->width - 1;
                fromY = (int)map->height - 1;
                toX = 0;
                toY = 0;
            } break;
        }

        currentX = fromX;
        currentY = fromY;
    }
    else if (currentX == toX)
    {

        currentX = fromX;
        currentY += SIGN(toY - fromY);
    }
    else
    {

        currentX += SIGN(toX - fromX);
    }

    if (((toY - fromY > 0) && (currentY > toY)) || ((toY - fromY < 0) && (currentY < toY)))
    {

        currentLayer = NULL;
        fromX = 0;
        fromY = 0;
        toX = 0;
        toY = 0;
        currentX = 0;
        currentY = 0;
        return false;
    }

    int index = (currentY*(int)map->width) + currentX;
    if ((index < 0) || (index >= (int)layer->tilesLength))
    {
        currentLayer = NULL;
        fromX = 0;
        fromY = 0;
        toX = 0;
        toY = 0;
        currentX = 0;
        currentY = 0;
        return false;
    }

    const uint32_t rawGid2 = layer->tiles[index];

    const uint32_t gid = GetGid(rawGid2, NULL, NULL, NULL, NULL);

    TmxTile tile2 = { ZERO_INIT };
    if (gid < map->gidsToTilesLength) tile2 = map->gidsToTiles[gid];

    if (rawGid != NULL) *rawGid = rawGid2;

    if (tile != NULL) *tile = tile2;

    if (tileRect != NULL)
    {

        tileRect->x = (float)((uint32_t)currentX*map->tileWidth);
        tileRect->y = (float)((uint32_t)currentY*map->tileHeight);
        tileRect->width = tile2.dimensions.x;
        tileRect->height = tile2.dimensions.y;
    }

    return true;
}

void DrawTMXLayersInternal(const TmxMap *map, const Camera2D *camera, const Rectangle *viewport, const TmxLayer *layers,
    uint32_t layersLength, RaytmxTransform transform, Color tint)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0)) return;

    for (uint32_t i = 0; i < layersLength; i++)
    {
        const TmxLayer layer = layers[i];

        if (!layer.visible) continue;

        Color layerTint = tint;
        layerTint.a = (unsigned char)((double)layerTint.a*layer.opacity);
        if (layer.hasTintColor) layerTint = ColorTint(layerTint, layer.tintColor);

        Rectangle viewport2 = { ZERO_INIT };
        if (viewport != NULL) viewport2 = *viewport;
        else if (camera != NULL)
        {
            viewport2.width = (float)GetScreenWidth()/camera->zoom;
            viewport2.height = (float)GetScreenHeight()/camera->zoom;
            viewport2.x = camera->target.x - (viewport2.width/2.0f);
            viewport2.y = camera->target.y - (viewport2.height/2.0f);
        }
        else
        {
            viewport2.x = transform.position.x;
            viewport2.y = transform.position.y;
            viewport2.width = (float)(map->width*map->tileWidth);
            viewport2.height = (float)(map->height*map->tileHeight);
        }

        RaytmxTransform transform2 = transform;

        transform2.parallax.x *= (float)layer.parallaxX;
        transform2.parallax.y *= (float)layer.parallaxY;

        transform2.position.x += (float)layer.offsetX + (transform2.cameraOffset.x*(1.0f - transform2.parallax.x));
        transform2.position.y += (float)layer.offsetY + (transform2.cameraOffset.y*(1.0f - transform2.parallax.y));

        transform2.position.x = roundf(transform2.position.x);
        transform2.position.y = roundf(transform2.position.y);

        switch (layer.type)
        {
            case LAYER_TYPE_TILE_LAYER: DrawTMXTileLayer(map, viewport2, layer, transform2, layerTint); break;
            case LAYER_TYPE_OBJECT_GROUP: DrawTMXObjectGroup(map, viewport2, layer, transform2, layerTint); break;
            case LAYER_TYPE_IMAGE_LAYER: DrawTMXImageLayer(map, viewport2, layer, transform2, layerTint); break;
            case LAYER_TYPE_GROUP:
                DrawTMXLayersInternal(map, camera, &viewport2, layer.layers, layer.layersLength, transform2, layerTint);
                break;
        }
    }
}

void DrawTMXTileLayer(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint)
{
    if ((map == NULL) || (layer.type != LAYER_TYPE_TILE_LAYER) || (layer.exact.tileLayer.tilesLength == 0)) return;

    uint32_t rawGid = 0;
    Rectangle destRect = { ZERO_INIT };
    IterateTileLayer(NULL, NULL, NULL, NULL, NULL);
    while (IterateTileLayer(map, &(layer.exact.tileLayer), &rawGid, NULL, &destRect))
        DrawTMXLayerTile(map, viewport, transform, rawGid, destRect, tint);
}

void DrawTextureTile(Texture2D texture, Rectangle source, Rectangle dest, bool flipX, bool flipY, bool flipDiag,
    Color tint)
{

    if (texture.id == 0) return;

    const float width = (float)texture.width;
    const float height = (float)texture.height;
    const Vector2 sourceTopLeft = { source.x/width, source.y/height };
    Vector2 sourceTopRight = { (source.x + source.width)/width, source.y/height };
    Vector2 sourceBottomLeft = { source.x/width, (source.y + source.height)/height };
    const Vector2 sourceBottomRight = { (source.x + source.width)/width, (source.y + source.height)/height };

    if (flipDiag)
    {

        const Vector2 temp = sourceBottomLeft;
        sourceBottomLeft = sourceTopRight;
        sourceTopRight = temp;
    }

    const Vector2 destTopLeft = { dest.x, dest.y };
    const Vector2 destTopRight = { dest.x + dest.width, dest.y };
    const Vector2 destBottomLeft = { dest.x, dest.y + dest.height };
    const Vector2 destBottomRight = { dest.x + dest.width, dest.y + dest.height };

    rlSetTexture(texture.id);
    rlBegin(RL_QUADS);
    {
        rlColor4ub(tint.r, tint.g, tint.b, tint.a);
        rlNormal3f(0.0f, 0.0f, 1.0f);

        if (flipX && !flipY) rlTexCoord2f(sourceTopRight.x, sourceTopRight.y);
        else if (flipY && !flipX) rlTexCoord2f(sourceBottomLeft.x, sourceBottomLeft.y);
        else rlTexCoord2f(sourceTopLeft.x, sourceTopLeft.y);

        if (flipX && flipY) rlVertex2f(destBottomRight.x, destBottomRight.y);
        else rlVertex2f(destTopLeft.x, destTopLeft.y);

        if (flipX && !flipY) rlTexCoord2f(sourceBottomRight.x, sourceBottomRight.y);
        else if (flipY && !flipX) rlTexCoord2f(sourceTopLeft.x, sourceTopLeft.y);
        else rlTexCoord2f(sourceBottomLeft.x, sourceBottomLeft.y);

        if (flipX && flipY) rlVertex2f(destTopRight.x, destTopRight.y);
        else rlVertex2f(destBottomLeft.x, destBottomLeft.y);

        if (flipX && !flipY) rlTexCoord2f(sourceBottomLeft.x, sourceBottomLeft.y);
        else if (flipY && !flipX) rlTexCoord2f(sourceTopRight.x, sourceTopRight.y);
        else rlTexCoord2f(sourceBottomRight.x, sourceBottomRight.y);

        if (flipX && flipY) rlVertex2f(destTopLeft.x, destTopLeft.y);
        else rlVertex2f(destBottomRight.x, destBottomRight.y);

        if (flipX && !flipY) rlTexCoord2f(sourceTopLeft.x, sourceTopLeft.y);
        else if (flipY && !flipX) rlTexCoord2f(sourceBottomRight.x, sourceBottomRight.y);
        else rlTexCoord2f(sourceTopRight.x, sourceTopRight.y);

        if (flipX && flipY) rlVertex2f(destBottomLeft.x, destBottomLeft.y);
        else rlVertex2f(destTopRight.x, destTopRight.y);
    }
    rlEnd();
    rlSetTexture(0);
}

void DrawTMXLayerTile(const TmxMap *map, Rectangle viewport, RaytmxTransform transform, uint32_t rawGid,
    Rectangle destRect, Color tint)
{
    if ((map == NULL) || (tint.a == 0)) return;

    bool flipX = false;
    bool flipY = false;
    bool flipDiag = false;
    bool rotateHexag120 = false;
    uint32_t gid = GetGid(rawGid, &flipX, &flipY, &flipDiag, &rotateHexag120);

    if (gid >= map->gidsToTilesLength) return;

    TmxTile tile = map->gidsToTiles[gid];

    if (tile.gid == 0) return;

    if (tile.hasAnimation && (tile.frameIndex < tile.animation.framesLength) &&
        (tile.animation.frames[tile.frameIndex].gid < map->gidsToTilesLength))
    {

        gid = tile.animation.frames[tile.frameIndex].gid;
        if (gid < map->gidsToTilesLength) tile = map->gidsToTiles[gid];
    }

    destRect.x += transform.position.x + tile.offset.x;
    destRect.y += transform.position.y + tile.offset.y + map->tileHeight - tile.sourceRect.height;

    if (CheckCollisionRecs(viewport, destRect))
        DrawTextureTile(tile.texture, tile.sourceRect, destRect, flipX, flipY, flipDiag, tint);
}

void DrawTMXObjectTile(const TmxMap *map, Rectangle viewport, uint32_t rawGid, RaytmxTransform transform, float width,
    float height, Color tint)
{
    if ((map == NULL) || (width <= 0) || (height <= 0) || (tint.a == 0)) return;

    bool flipX = false;
    bool flipY = false;
    bool flipDiag = false;
    bool rotateHexag120 = false;

    uint32_t gid = GetGid(rawGid, &flipX, &flipY, &flipDiag, &rotateHexag120);

    if (gid >= map->gidsToTilesLength) return;

    TmxTile tile = map->gidsToTiles[gid];

    if (tile.gid == 0) return;

    if (tile.hasAnimation && (tile.frameIndex < tile.animation.framesLength) &&
        (tile.animation.frames[tile.frameIndex].gid < map->gidsToTilesLength))
    {

        gid = tile.animation.frames[tile.frameIndex].gid;
        if (gid < map->gidsToTilesLength) tile = map->gidsToTiles[gid];
    }

    const Rectangle destRect = { transform.position.x + tile.offset.x, transform.position.y + tile.offset.y - height,
        width, height };

    if (CheckCollisionRecs(viewport, destRect))
        DrawTextureTile(tile.texture, tile.sourceRect, destRect, flipX, flipY, flipDiag, tint);
}

void DrawTMXObjectGroup(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint)
{
    if ((map == NULL) || (layer.type != LAYER_TYPE_OBJECT_GROUP) || (tint.a == 0)) return;

    const TmxObjectGroup objectGroup = layer.exact.objectGroup;
    tint = ColorTint(objectGroup.color, tint);

    for (int32_t i = 0; i < (int32_t)objectGroup.objectsLength; i++)
    {

        const TmxObject object = (objectGroup.drawOrder == OBJECT_GROUP_DRAW_ORDER_INDEX)? objectGroup.objects[i] :
            objectGroup.objects[objectGroup.ySortedObjects[i]];

        if (object.type == OBJECT_TYPE_TILE)
        {
            RaytmxTransform transform2 = transform;
            transform2.position.x += (float)object.x;
            transform2.position.y += (float)object.y;

            DrawTMXObjectTile(map, viewport, object.gid, transform2, (float)object.width, (float)object.height, tint);
        }
        else
        {
            Rectangle aabb2 = object.aabb;
            aabb2.x += transform.position.x;
            aabb2.y += transform.position.y;

            if (CheckCollisionRecs(viewport, aabb2))
            {
                switch (object.type)
                {
                    case OBJECT_TYPE_RECTANGLE:
                    {
                        const Rectangle rectangle = { transform.position.x + (float)object.x,
                            transform.position.y + (float)object.y, (float)object.width, (float)object.height };
                        DrawRectangleRec(rectangle, tint);
                    } break;
                    case OBJECT_TYPE_ELLIPSE:
                    {

                        const float radiusX = (float)object.width/2.0f;
                        const float radiusY = (float)object.height/2.0f;
                        DrawEllipse((int)(transform.position.x + (float)object.x + radiusX),
                            (int)(transform.position.y + (float)object.y + radiusY), radiusX, radiusY, tint);
                    } break;
                    case OBJECT_TYPE_POINT:
                    {

                        const Vector2 center = { transform.position.x + (float)object.x,
                            transform.position.y + (float)object.y };
                        DrawCircleV(center, (float)map->tileWidth/4.0f, tint);
                    } break;
                    case OBJECT_TYPE_POLYGON:
                    case OBJECT_TYPE_POLYLINE:
                    {

                        memcpy(object.drawPoints, object.points, sizeof(Vector2)*object.pointsLength);
                        for (uint32_t i = 0; i < object.pointsLength; i++)
                        {

                            object.drawPoints[i].x += transform.position.x + (float)object.x;
                            object.drawPoints[i].y += transform.position.y + (float)object.y;
                        }

                        if (object.type == OBJECT_TYPE_POLYGON)
                        {

                            DrawTriangleFan(object.drawPoints, object.pointsLength, tint);
                        }
                        else
                        {

                            for (uint32_t i = 1; i < object.pointsLength; i++)
                            {
                                DrawLineEx(object.drawPoints[i - 1], object.drawPoints[i], TMX_LINE_THICKNESS, tint);
                            }
                        }
                    } break;
                    case OBJECT_TYPE_TEXT:
                    {
                        for (uint32_t i = 0; i < object.text->linesLength; i++)
                        {
                            Vector2 position = object.text->lines[i].position;
                            position.x += transform.position.x;
                            position.y += transform.position.y;
                            DrawTextEx(object.text->lines[i].font, object.text->lines[i].content, position,
                                (float)object.text->pixelSize, object.text->lines[i].spacing, object.text->color);
                        }
                    } break;
                    case OBJECT_TYPE_TILE:

                    break;
                }
            }
        }
    }
}

void DrawTMXImageLayer(const TmxMap *map, Rectangle viewport, TmxLayer layer, RaytmxTransform transform, Color tint)
{
    if ((map == NULL) || (layer.type != LAYER_TYPE_IMAGE_LAYER) || !layer.exact.imageLayer.hasImage ||
        (layer.exact.imageLayer.image.width == 0) || (layer.exact.imageLayer.image.height == 0) || (tint.a == 0))
    {
        return;
    }

    const TmxImageLayer imageLayer = layer.exact.imageLayer;

    Rectangle imageRect = { transform.position.x, transform.position.y, (float)imageLayer.image.width,
        (float)imageLayer.image.height };

    if (!imageLayer.repeatX && !imageLayer.repeatY && CheckCollisionRecs(viewport, imageRect))
        DrawTextureV(imageLayer.image.texture, transform.position, tint);
    else if (imageLayer.repeatX || imageLayer.repeatY)
    {

        const int coefficientX = (int)(viewport.x - imageRect.x)/(int)imageRect.width;
        const int coefficientY = (int)(viewport.y - imageRect.y)/(int)imageRect.height;
        float x0 = imageRect.x + (imageRect.width*(float)coefficientX);
        float y0 = imageRect.y + (imageRect.height*(float)coefficientY);

        if (imageLayer.repeatX) imageRect.x = x0;

        if (imageLayer.repeatY) imageRect.y = y0;

        if (CheckCollisionRecs(viewport, imageRect))
        {

            if (imageLayer.repeatX) x0 -= imageRect.width;
            if (imageLayer.repeatY) y0 -= imageRect.height;

            const Rectangle sourceRect = { 0.0f, 0.0f, (float)imageLayer.image.width, (float)imageLayer.image.height };

            const Vector2 origin = { 0.0f, 0.0f };

            if (imageLayer.repeatX && imageLayer.repeatY)
            {

                for (float x = x0; x <= viewport.x + viewport.width; x += imageRect.width)
                {
                    for (float y = y0; y <= viewport.y + viewport.height; y += imageRect.height)
                    {
                        imageRect.x = x;
                        imageRect.y = y;
                        DrawTexturePro(imageLayer.image.texture, sourceRect, imageRect, origin, 0.0f, tint);
                    }
                }
            }
            else if (imageLayer.repeatX)
            {

                for (float x = x0; x <= viewport.x + viewport.width; x += imageRect.width)
                {
                    imageRect.x = x;
                    DrawTexturePro(imageLayer.image.texture, sourceRect, imageRect, origin, 0.0f, tint);
                }
            }
            else if (imageLayer.repeatY)
            {

                for (float y = y0; y <= viewport.y + viewport.height; y += imageRect.height)
                {
                    imageRect.y = y;
                    DrawTexturePro(imageLayer.image.texture,sourceRect, imageRect, origin, 0.0f, tint);
                }
            }
        }
    }
}

bool CheckCollisionLinePoly(Vector2 startPos, Vector2 endPos, Vector2 polyPos, Vector2 *points, int pointCount)
{
    if (pointCount < 3) return false;

    int nextIndex = 0;
    for (int currentIndex = 0; currentIndex < pointCount; currentIndex++)
    {

        nextIndex = currentIndex + 1;
        if (nextIndex == pointCount) nextIndex = 0;

        Vector2 currentPoint = points[currentIndex];
        currentPoint.x += polyPos.x;
        currentPoint.y += polyPos.y;
        Vector2 nextPoint = points[nextIndex];
        nextPoint.x += polyPos.x;
        nextPoint.y += polyPos.y;

        Vector2 collisionPoint = { ZERO_INIT };
        if (CheckCollisionLines(startPos, endPos, currentPoint, nextPoint, &collisionPoint)) return true;
    }

    return false;
}

bool CheckCollisionPolyPoly(Vector2 polyPos1, Vector2 *points1, int pointCount1, Vector2 polyPos2, Vector2 *points2,
    int pointCount2)
{

    if ((points1 == NULL) || (pointCount1 < 3) || (points2 == NULL) || (pointCount2 < 3)) return false;

    int nextIndex = 0;
    for (int currentIndex = 0; currentIndex < pointCount1; currentIndex++)
    {

        nextIndex = currentIndex + 1;
        if (nextIndex == pointCount1) nextIndex = 0;

        Vector2 currentPoint = points1[currentIndex];
        currentPoint.x += polyPos1.x;
        currentPoint.y += polyPos1.y;
        Vector2 nextPoint = points1[nextIndex];
        nextPoint.x += polyPos1.x;
        nextPoint.y += polyPos1.y;

        if (CheckCollisionLinePoly(currentPoint, nextPoint, polyPos2, points2, pointCount2)) return true;
    }

    if (CheckCollisionPointPoly(points1[0], points2, pointCount2)) return true;

    if (CheckCollisionPointPoly(points2[0], points1, pointCount1)) return true;

    return false;
}

RAYTMX_DEC bool CheckCollisionTMXObjects(TmxObject object1, TmxObject object2)
{

    if (!CheckCollisionRecs(object1.aabb,object2.aabb)) return false;

    switch (object1.type)
    {
        case OBJECT_TYPE_RECTANGLE:
        case OBJECT_TYPE_ELLIPSE:
        case OBJECT_TYPE_TEXT:
        case OBJECT_TYPE_TILE:
            switch (object2.type)
            {
                case OBJECT_TYPE_RECTANGLE:
                case OBJECT_TYPE_ELLIPSE:
                case OBJECT_TYPE_TEXT:
                case OBJECT_TYPE_TILE:
                {

                    return true;
                }

                case OBJECT_TYPE_POINT:
                {
                    Vector2 point = { ZERO_INIT };
                    point.x = (float)object2.x;
                    point.y = (float)object2.y;
                    return CheckCollisionPointRec(point, object1.aabb);
                }

                case OBJECT_TYPE_POLYGON:
                case OBJECT_TYPE_POLYLINE:
                {

                    Vector2 points[4] = { ZERO_INIT };
                    points[0].x = 0.0f;
                    points[0].y = 0.0f;
                    points[1].x = (float)object1.width;
                    points[1].y = 0.0f;
                    points[2].x = (float)object1.width;
                    points[2].y = (float)object1.height;
                    points[3].x = 0.0f;
                    points[3].y = (float)object1.height;
                    Vector2 position1 = { ZERO_INIT };
                    position1.x = (float)object1.x;
                    position1.y = (float)object1.y;
                    Vector2 position2 = { ZERO_INIT };
                    position2.x = (float)object2.x;
                    position2.y = (float)object2.y;
                    return CheckCollisionPolyPoly(position1, points, 4, position2, object2.points,
                        object2.pointsLength);
                }
        } break;

        case OBJECT_TYPE_POINT:
            switch (object2.type)
            {
                case OBJECT_TYPE_RECTANGLE:
                case OBJECT_TYPE_ELLIPSE:
                case OBJECT_TYPE_TEXT:
                case OBJECT_TYPE_TILE:
                {
                    Vector2 point = { ZERO_INIT };
                    point.x = (float)object1.x;
                    point.y = (float)object1.y;
                    return CheckCollisionPointRec(point, object2.aabb);
                }

                case OBJECT_TYPE_POINT:
                {

                    return (fabs(object1.x - object2.x) < 0.01) && (fabs(object1.y - object2.y) < 0.01);
                }

                case OBJECT_TYPE_POLYGON:
                case OBJECT_TYPE_POLYLINE:
                {
                    Vector2 point = { ZERO_INIT };

                    point.x = (float)(object1.x - object2.x);
                    point.y = (float)(object1.y - object2.y);
                    return CheckCollisionPointPoly(point, object2.points, object2.pointsLength);
                }
            } break;

        case OBJECT_TYPE_POLYGON:
        case OBJECT_TYPE_POLYLINE:
            switch (object2.type)
            {
                case OBJECT_TYPE_RECTANGLE:
                case OBJECT_TYPE_ELLIPSE:
                case OBJECT_TYPE_TEXT:
                case OBJECT_TYPE_TILE:
                {

                    Vector2 points[4] = { ZERO_INIT };
                    points[0].x = 0.0f;
                    points[0].y = 0.0f;
                    points[1].x = (float)object2.width;
                    points[1].y = 0.0f;
                    points[2].x = (float)object2.width;
                    points[2].y = (float)object2.height;
                    points[3].x = 0.0f;
                    points[3].y = (float)object2.height;
                    Vector2 position1 = { ZERO_INIT };
                    position1.x = (float)object1.x;
                    position1.y = (float)object1.y;
                    Vector2 position2 = { ZERO_INIT };
                    position2.x = (float)object2.x;
                    position2.y = (float)object2.y;
                    return CheckCollisionPolyPoly(position1, points, 4, position2, object2.points,
                        object2.pointsLength);
                }

                case OBJECT_TYPE_POINT:
                {
                    Vector2 point = { ZERO_INIT };

                    point.x = (float)(object2.x - object1.x);
                    point.y = (float)(object2.y - object1.y);
                    return CheckCollisionPointPoly(point, object1.points, object1.pointsLength);
                }

                case OBJECT_TYPE_POLYGON:
                case OBJECT_TYPE_POLYLINE:
                {
                    Vector2 position1 = { ZERO_INIT };
                    position1.x = (float)object1.x;
                    position1.y = (float)object1.y;
                    Vector2 position2 = { ZERO_INIT };
                    position2.x = (float)object2.x;
                    position2.y = (float)object2.y;
                    return CheckCollisionPolyPoly(position1, object1.points, object1.pointsLength, position2,
                        object2.points, object2.pointsLength);
                }
            } break;
    }

    return false;
}

TmxObject TranslateObject(TmxObject object, float dx, float dy)
{

    object.x += (double)dx;
    object.y += (double)dy;

    object.aabb.x += dx;
    object.aabb.y += dy;

    return object;
}

bool CheckCollisionTMXTileLayerObject(const TmxMap *map, const TmxLayer *layers, uint32_t layersLength,
    TmxObject object, TmxObject *outputObject)
{
    if ((map == NULL) || (layers == NULL) || (layersLength == 0)) return false;

    for (uint32_t i = 0; i < layersLength; i++)
    {
        if (layers[i].type == LAYER_TYPE_TILE_LAYER)
        {

            TmxTile tile = { ZERO_INIT };
            Rectangle tileRect = { ZERO_INIT };
            IterateTileLayer(NULL, NULL, NULL, NULL, NULL);
            while (IterateTileLayer(map, &(layers[i].exact.tileLayer), NULL, &tile, &tileRect))
            {

                for (uint32_t j = 0; j < tile.objectGroup.objectsLength; j++)
                {

                    const TmxObject object2 = TranslateObject(tile.objectGroup.objects[j], tileRect.x, tileRect.y);

                    if (CheckCollisionTMXObjects(object2, object))
                    {
                        if (outputObject != NULL) *outputObject = object2;
                        return true;
                    }
                }
            }
        }
        else if (layers[i].type == LAYER_TYPE_GROUP)
        {
            if (CheckCollisionTMXTileLayerObject(map, layers[i].layers, layers[i].layersLength, object, outputObject))
                return true;
        }
    }

    return false;
}

bool CheckCollisionTMXObjectGroupObject(TmxObjectGroup group, TmxObject object, TmxObject *outputObject)
{
    for (size_t i = 0; i < group.objectsLength; i++)
    {
        if (CheckCollisionTMXObjects(group.objects[i], object))
        {
            if (outputObject != NULL) *outputObject = group.objects[i];
            return true;
        }
    }

    return false;
}

void TraceLogTMXTilesets(int logLevel, TmxOrientation orientation, TmxTileset *tilesets, uint32_t tilesetsLength,
    int numSpaces)
{
    for (uint32_t i = 0; (tilesets != NULL) && (i < tilesetsLength); i++)
    {
        const TmxTileset tileset = tilesets[i];

        if (i == 0) TraceLog(logLevel, "tilesets:");
        TraceLog(logLevel, "  \"%s\":", tileset.name != NULL ? tileset.name : "");
        TraceLog(logLevel, "    first GID: %u", tileset.firstGid);
        TraceLog(logLevel, "    last GID: %u", tileset.lastGid);
        if (tileset.source != NULL) TraceLog(logLevel, "    source: \"%s\"", tileset.source);
        if ((tileset.classString != NULL) && (tileset.classString[0] != '\0'))
            TraceLog(logLevel, "    class: \"%s\"", tileset.classString);
        TraceLog(logLevel, "    tile width: %u", tileset.tileWidth);
        TraceLog(logLevel, "    tile height: %u", tileset.tileHeight);
        if (tileset.spacing != 0) TraceLog(logLevel, "    spacing: %u", tileset.spacing);
        if (tileset.margin != 0) TraceLog(logLevel, "    margin: %u", tileset.margin);
        TraceLog(logLevel, "    tile count: %u", tileset.tileCount);
        TraceLog(logLevel, "    columns: %u", tileset.columns);
        if (tileset.tileOffsetX != 0) TraceLog(logLevel, "    tile offset X: %d", tileset.tileOffsetX);
        if (tileset.tileOffsetY != 0) TraceLog(logLevel, "    tile offset Y: %d", tileset.tileOffsetY);

        if (((orientation == ORIENTATION_ORTHOGONAL) && (tileset.objectAlignment != OBJECT_ALIGNMENT_BOTTOM_LEFT)) ||
            ((orientation == ORIENTATION_ISOMETRIC) && (tileset.objectAlignment != OBJECT_ALIGNMENT_BOTTOM)))
        {
            switch (tileset.objectAlignment)
            {
                case OBJECT_ALIGNMENT_UNSPECIFIED: TraceLog(logLevel, "    object alignment: unspecified"); break;
                case OBJECT_ALIGNMENT_TOP_LEFT: TraceLog(logLevel, "    object alignment: top-left"); break;
                case OBJECT_ALIGNMENT_TOP: TraceLog(logLevel, "    object alignment: top"); break;
                case OBJECT_ALIGNMENT_TOP_RIGHT: TraceLog(logLevel, "    object alignment: top-right"); break;
                case OBJECT_ALIGNMENT_LEFT: TraceLog(logLevel, "    object alignment: left"); break;
                case OBJECT_ALIGNMENT_CENTER: TraceLog(logLevel, "    object alignment: center"); break;
                case OBJECT_ALIGNMENT_RIGHT: TraceLog(logLevel, "    object alignment: right"); break;
                case OBJECT_ALIGNMENT_BOTTOM_LEFT: TraceLog(logLevel, "    object alignment: bottom-left"); break;
                case OBJECT_ALIGNMENT_BOTTOM: TraceLog(logLevel, "    object alignment: bottom"); break;
                case OBJECT_ALIGNMENT_BOTTOM_RIGHT: TraceLog(logLevel, "    object alignment: bottom-right"); break;
            }
        }

        if (tileset.hasImage)
        {
            TraceLog(logLevel, "    image:");
            TraceLog(logLevel, "      source: \"%s\"", tileset.image.source != NULL ? tileset.image.source : "");
            if (tileset.image.hasTrans) TraceLog(logLevel, "      trans: 0x%08X", tileset.image.trans);
            if (tileset.image.width != 0) TraceLog(logLevel, "      width: %u", tileset.image.width);
            if (tileset.image.height != 0) TraceLog(logLevel, "      height: %u", tileset.image.height);
            TraceLog(logLevel, "      texture (ID): %u", tileset.image.texture.id);
        }

        for (uint32_t j = 0; (tileset.tiles != NULL) && (j < tileset.tilesLength); j++)
        {
            const TmxTilesetTile tile = tileset.tiles[j];

            if (j == 0) TraceLog(logLevel, "    tiles:");
            TraceLog(logLevel, "      ID: %u", tile.id);

            if (tile.hasAnimation)
            {
                for (uint32_t i = 0; (tile.animation.frames != NULL) && (i < tile.animation.framesLength); i++)
                {
                    if (i == 0) TraceLog(logLevel, "      frames:");
                    TraceLog(logLevel, "        (G)ID: %u", tile.animation.frames[i].gid);
                    if ((tileset.classString != NULL) && (tileset.classString[0] != '\0'))
                        TraceLog(logLevel, "          class: \"%s\"", tileset.classString);
                    TraceLog(logLevel, "          duration: %f", tile.animation.frames[i].duration);
                }
            }

            TraceLogTMXProperties(logLevel, tile.properties, tile.propertiesLength, 8);
            if (tile.hasImage && (tile.image.texture.id != tileset.image.texture.id))
            {

                if (tile.x != 0) TraceLog(logLevel, "      x: %d", tile.x);
                if (tile.y != 0) TraceLog(logLevel, "      y: %d", tile.y);
                if (tile.width != tile.image.width) TraceLog(logLevel, "      width: %u", tile.width);
                if (tile.height != tile.image.height) TraceLog(logLevel, "      height: %u", tile.height);
                TraceLog(logLevel, "      image:");
                TraceLog(logLevel, "        source: \"%s\"", tile.image.source != NULL ? tile.image.source : "");
                if (tile.image.hasTrans) TraceLog(logLevel, "        trans: 0x%08X", tile.image.trans);
                if (tile.image.width != 0) TraceLog(logLevel, "        width: %u", tile.image.width);
                if (tile.image.height != 0) TraceLog(logLevel, "        height: %u", tile.image.height);
                TraceLog(logLevel, "        texture (ID): %u", tile.image.texture.id);
            }

            if (tile.objectGroup.objectsLength > 0)
            {
                if (tmxLogFlags & LOG_SKIP_OBJECTS)
                    TraceLog(logLevel, "      skipping %u objects", tile.objectGroup.objectsLength);
                else if (tile.objectGroup.objects != NULL)
                {
                    TraceLog(logLevel, "      objects:");
                    for (uint32_t k = 0; k < tile.objectGroup.objectsLength; k++)
                    {
                        TraceLogTMXObject(logLevel, tile.objectGroup.objects[k], numSpaces + 2);
                    }
                }
            }
        }

        TraceLogTMXProperties(logLevel, tileset.properties, tileset.propertiesLength, 2);
    }
}

void TraceLogTMXProperties(int logLevel, TmxProperty *properties, uint32_t propertiesLength, int numSpaces)
{
    char padding[16] = { ZERO_INIT };
    StringCopyN(padding, "                ", numSpaces);

    if (tmxLogFlags & LOG_SKIP_PROPERTIES) TraceLog(logLevel, "%sskipped %u properties", padding, propertiesLength);
    else
    {
        for (uint32_t i = 0; (properties != NULL) && (i < propertiesLength); i++)
        {
            const TmxProperty property = properties[i];

            if (i == 0) TraceLog(logLevel, "%sproperties:", padding);

            switch (property.type)
            {
                case PROPERTY_TYPE_STRING:
                case PROPERTY_TYPE_FILE:
                {
                    TraceLog(logLevel, "%s  \"%s\": \"%s\"", padding, property.name != NULL ? property.name : "",
                        property.stringValue);
                } break;
                case PROPERTY_TYPE_INT:
                case PROPERTY_TYPE_OBJECT:
                {
                    TraceLog(logLevel, "%s  \"%s\": %d", padding, property.name, property.intValue);
                } break;
                case PROPERTY_TYPE_FLOAT:
                {

                    TraceLog(logLevel, "%s  \"%s\": %f", padding, property.name, property.floatValue);
                } break;
                case PROPERTY_TYPE_BOOL:
                {

                    TraceLog(logLevel, "%s  \"%s\": %s", padding, property.name, property.boolValue? "true" : "false");
                } break;
                case PROPERTY_TYPE_COLOR:
                {

                    TraceLog(logLevel, "%s  \"%s\": 0x%08X", padding, property.name, property.colorValue);
                } break;
            }
        }
    }
}

void TraceLogTMXLayers(int logLevel, TmxLayer *layers, uint32_t layersLength, int numSpaces)
{
    char padding[16] = { ZERO_INIT };
    StringCopyN(padding, "                ", numSpaces);

    if (tmxLogFlags & LOG_SKIP_LAYERS) TraceLog(logLevel, "%sskipped %u layers", padding, layersLength);
    else
    {
        uint32_t numTileLayers = 0;
        uint32_t numObjectGroups = 0;
        uint32_t numImageLayers = 0;
        for (uint32_t i = 0; (layers != NULL) && (i < layersLength); i++)
        {
            const TmxLayer layer = layers[i];

            if (i == 0) TraceLog(logLevel, "%slayers:", padding);

            if ((layer.type == LAYER_TYPE_GROUP) ||
                ((layer.type == LAYER_TYPE_TILE_LAYER) && !(tmxLogFlags & LOG_SKIP_TILE_LAYERS)) ||
                ((layer.type == LAYER_TYPE_OBJECT_GROUP) && !(tmxLogFlags & LOG_SKIP_OBJECT_GROUPS)) ||
                ((layer.type == LAYER_TYPE_IMAGE_LAYER) && !(tmxLogFlags & LOG_SKIP_IMAGE_LAYERS)))
            {

                TraceLog(logLevel, "%s  \"%s\":", padding, layer.name != NULL ? layer.name : "");
                switch (layer.type)
                {
                    case LAYER_TYPE_TILE_LAYER: TraceLog(logLevel, "%s    type: tile layer", padding); break;
                    case LAYER_TYPE_OBJECT_GROUP: TraceLog(logLevel, "%s    type: object layer", padding); break;
                    case LAYER_TYPE_IMAGE_LAYER: TraceLog(logLevel, "%s    type: image layer", padding); break;
                    case LAYER_TYPE_GROUP: TraceLog(logLevel, "%s    type: group", padding); break;
                }
                if (layer.id > 0) TraceLog(logLevel, "%s    ID: %u", padding, layer.id);
                if (!layer.visible) TraceLog(logLevel, "%s    visible: false", padding);
                if ((layer.classString != NULL) && (layer.classString[0] != '\0'))
                    TraceLog(logLevel, "%s    class: \"%s\"", padding, layer.classString);
                if (layer.offsetX != 0) TraceLog(logLevel, "%s    offset X: %d", padding, layer.offsetX);
                if (layer.offsetY != 0) TraceLog(logLevel, "%s    offset Y: %d", padding, layer.offsetY);
                if (layer.parallaxX != 1.0) TraceLog(logLevel, "%s    parallax X: %f", padding, layer.parallaxX);
                if (layer.parallaxY != 1.0) TraceLog(logLevel, "%s    parallax Y: %f", padding, layer.parallaxY);
                if (layer.opacity != 1.0) TraceLog(logLevel, "%s    opacity: %f", padding, layer.opacity);
                if (layer.hasTintColor) TraceLog(logLevel, "%s    tint color: 0x%08X", padding, layer.tintColor);
                TraceLogTMXProperties(logLevel, layer.properties, layer.propertiesLength, numSpaces + 4);
            }

            switch (layer.type)
            {
                case LAYER_TYPE_TILE_LAYER:
                {
                    numTileLayers += 1;
                    if (tmxLogFlags & LOG_SKIP_TILE_LAYERS) continue;

                    if (layer.exact.tileLayer.width != 0)
                        TraceLog(logLevel, "%s    width: %u", padding, layer.exact.tileLayer.width);
                    if (layer.exact.tileLayer.height != 0)
                        TraceLog(logLevel, "%s    height: %u", padding, layer.exact.tileLayer.height);
                    if (tmxLogFlags & LOG_SKIP_TILES)
                        TraceLog(logLevel, "%s    skipping %u tiles", padding, layer.exact.tileLayer.tilesLength);
                    else
                    {
                        for (uint32_t j = 0; j < layer.exact.tileLayer.tilesLength; j++)
                        {
                            if (j == 0) TraceLog(logLevel, "%s    tiles:", padding);
                            TraceLog(logLevel, "%s      GID: %u", padding, layer.exact.tileLayer.tiles[j]);
                        }
                    }
                } break;
                case LAYER_TYPE_OBJECT_GROUP:
                {
                    numObjectGroups += 1;
                    if (tmxLogFlags & LOG_SKIP_OBJECT_GROUPS) continue;
                    if (layer.exact.objectGroup.hasColor)
                        TraceLog(logLevel, "%s    color: 0x%08X", padding, layer.exact.objectGroup.color);

                    if (layer.exact.objectGroup.drawOrder != OBJECT_GROUP_DRAW_ORDER_TOP_DOWN)
                    {
                        switch (layer.exact.objectGroup.drawOrder)
                        {
                            case OBJECT_GROUP_DRAW_ORDER_TOP_DOWN:
                            default:
                            {
                                TraceLog(logLevel, "%s    draw order: top-down", padding);
                            } break;
                            case OBJECT_GROUP_DRAW_ORDER_INDEX:
                            {
                                TraceLog(logLevel, "%s    draw order: index", padding);
                            } break;
                        }
                    }
                    if (tmxLogFlags & LOG_SKIP_OBJECTS)
                        TraceLog(logLevel, "%s    skipping %u objects", padding, layer.exact.objectGroup.objectsLength);
                    else if (layer.exact.objectGroup.objects != NULL)
                    {
                        for (uint32_t j = 0; j < layer.exact.objectGroup.objectsLength; j++)
                        {
                            if (j == 0) TraceLog(logLevel, "%s    objects:", padding);
                            TraceLogTMXObject(logLevel, layer.exact.objectGroup.objects[j], numSpaces);
                        }
                    }
                } break;
                case LAYER_TYPE_IMAGE_LAYER:
                {
                    numImageLayers += 1;
                    if (tmxLogFlags & LOG_SKIP_IMAGE_LAYERS) continue;

                    if (layer.exact.imageLayer.repeatX) TraceLog(logLevel, "%s    repeat X: true", padding);
                    if (layer.exact.imageLayer.repeatY) TraceLog(logLevel, "%s    repeat Y: true", padding);
                    if (layer.exact.imageLayer.hasImage)
                    {
                        const TmxImage image = layer.exact.imageLayer.image;

                        TraceLog(logLevel, "%s    image:", padding);
                        TraceLog(logLevel, "%s      source: \"%s\"", padding, image.source != NULL ? image.source : "");
                        if (layer.exact.imageLayer.image.hasTrans)
                            TraceLog(logLevel, "%s      trans: 0x%08X", padding, image.trans);
                        if (layer.exact.imageLayer.image.width != 0)
                            TraceLog(logLevel, "%s      width: %u", padding, image.width);
                        if (layer.exact.imageLayer.image.height != 0)
                            TraceLog(logLevel, "%s      height: %u", padding, image.height);
                        TraceLog(logLevel, "%s      texture (ID): %u", padding, image.texture.id);
                    }
                } break;
                case LAYER_TYPE_GROUP:
                {
                    TraceLogTMXLayers(logLevel, layer.layers, layer.layersLength, numSpaces + 4);
                } break;
            }
        }
        if (tmxLogFlags & LOG_SKIP_TILE_LAYERS && (numTileLayers > 0))
            TraceLog(logLevel, "%s  skipped %u tile layers", padding, numTileLayers);
        if (tmxLogFlags & LOG_SKIP_OBJECT_GROUPS && (numObjectGroups > 0))
            TraceLog(logLevel, "%s  skipped %u object layers", padding, numObjectGroups);
        if (tmxLogFlags & LOG_SKIP_IMAGE_LAYERS && (numImageLayers > 0))
            TraceLog(logLevel, "%s  skipped %u image layers", padding, numImageLayers);
    }
}

void TraceLogTMXObject(int logLevel, TmxObject object, int numSpaces)
{
    char padding[16] = { ZERO_INIT };
    StringCopyN(padding, "                ", numSpaces);

    TraceLog(logLevel, "%s      ID: %u", padding, object.id);
    TraceLog(logLevel, "%s        name: \"%s\"", padding, object.name != NULL ? object.name : "");
    switch (object.type)
    {
        case OBJECT_TYPE_RECTANGLE: TraceLog(logLevel, "%s        type: quad", padding); break;
        case OBJECT_TYPE_ELLIPSE: TraceLog(logLevel, "%s        type: ellipse", padding); break;
        case OBJECT_TYPE_POINT: TraceLog(logLevel, "%s        type: point", padding); break;
        case OBJECT_TYPE_POLYGON: TraceLog(logLevel, "%s        type: polygon", padding); break;
        case OBJECT_TYPE_POLYLINE: TraceLog(logLevel, "%s        type: polyline", padding); break;
        case OBJECT_TYPE_TEXT: TraceLog(logLevel, "%s        type: text", padding); break;
        case OBJECT_TYPE_TILE: TraceLog(logLevel, "%s        type: tile", padding); break;
    }

    if ((object.typeString != NULL) && (object.typeString[0] != '\0'))
        TraceLog(logLevel, "%s        type: \"%s\"", padding, object.typeString);
    if (object.x != 0.0) TraceLog(logLevel, "%s        x: %f", padding, object.x);
    if (object.y != 0.0) TraceLog(logLevel, "%s        y: %f", padding, object.y);
    if (object.width != 0.0) TraceLog(logLevel, "%s        width: %f", padding, object.width);
    if (object.height != 0.0) TraceLog(logLevel, "%s        height: %f", padding, object.height);
    if (object.rotation != 0.0) TraceLog(logLevel, "%s        rotation: %f", padding, object.rotation);
    if (object.gid > 0) TraceLog(logLevel, "%s        GID: %u", padding, object.gid);
    if (!object.visible) TraceLog(logLevel, "%s        visible: false", padding);
    if (object.templateString != NULL) TraceLog(logLevel, "%s        template: \"%s\"", padding, object.templateString);
    for (uint32_t k = 0; (object.points != NULL) && (k < object.pointsLength); k++)
    {
        if (k == 0) TraceLog(logLevel, "%s        points:", padding);
        TraceLog(logLevel, "%s          [%f, %f]", padding, object.points[k].x, object.points[k].y);
    }

    TraceLogTMXProperties(logLevel, object.properties, object.propertiesLength, numSpaces + 8);
    if (object.text != NULL)
    {
        TraceLog(logLevel, "%s        font family: \"%s\"",
            padding, object.text->fontFamily != NULL ? object.text->fontFamily : "");
        TraceLog(logLevel, "%s        pixel size: %u", padding, object.text->pixelSize);
        if (object.text->wrap) TraceLog(logLevel, "%s        wrap: true", padding);
        TraceLog(logLevel, "%s        color: 0x%08X", padding, object.text->color);
        if (object.text->bold) TraceLog(logLevel, "%s        bold: true", padding);
        if (object.text->italic) TraceLog(logLevel, "%s        italic: true", padding);
        if (object.text->underline) TraceLog(logLevel, "%s        underline: true", padding);
        if (object.text->strikeOut) TraceLog(logLevel, "%s        strike out: true", padding);
        if (object.text->kerning) TraceLog(logLevel, "%s        kerning: true", padding);
        switch (object.text->halign)
        {
            case HORIZONTAL_ALIGNMENT_LEFT: TraceLog(logLevel, "%s        horizontal align: left", padding); break;
            case HORIZONTAL_ALIGNMENT_CENTER: TraceLog(logLevel, "%s        horizontal align: center", padding); break;
            case HORIZONTAL_ALIGNMENT_RIGHT: TraceLog(logLevel, "%s        horizontal align: right", padding); break;
            case HORIZONTAL_ALIGNMENT_JUSTIFY:
            {
                TraceLog(logLevel, "%s        horizontal align: justify", padding);
            } break;
        }
        switch (object.text->valign)
        {
            case VERTICAL_ALIGNMENT_TOP: TraceLog(logLevel, "%s        vertical align: top", padding); break;
            case VERTICAL_ALIGNMENT_CENTER: TraceLog(logLevel, "%s        vertical align: center", padding); break;
            case VERTICAL_ALIGNMENT_BOTTOM: TraceLog(logLevel, "%s        vertical align: bottom", padding); break;
        }

        if ((object.text->content != NULL) && (object.text->content[0] != '\0'))
            TraceLog(logLevel, "%s        content: \"%s\"", padding, object.text->content);
    }
}

TmxProperty *AddProperty(RaytmxState *state)
{
    if (state == NULL) return NULL;

    RaytmxPropertyNode *node = (RaytmxPropertyNode *)MemAllocZero(sizeof(RaytmxPropertyNode));

    if (state->propertiesRoot == NULL) state->propertiesRoot = node;
    else state->propertiesTail->next = node;
    state->propertiesTail = node;
    state->propertiesLength += 1;

    return &(node->property);
}

void AddTileLayerTile(RaytmxState *state, uint32_t rawGid)
{
    if (state == NULL) return;

    RaytmxTileLayerTileNode *node = (RaytmxTileLayerTileNode *)MemAllocZero(sizeof(RaytmxTileLayerTileNode));
    node->gid = rawGid;

    if (state->layerTilesRoot == NULL) state->layerTilesRoot = node;
    else state->layerTilesTail->next = node;
    state->layerTilesTail = node;
    state->layerTilesLength += 1;
}

TmxTileset *AddTileset(RaytmxState *state)
{
    if (state == NULL) return NULL;

    RaytmxTilesetNode *node = (RaytmxTilesetNode *)MemAllocZero(sizeof(RaytmxTilesetNode));

    if (state->tilesetsRoot == NULL) state->tilesetsRoot = node;
    else state->tilesetsTail->next = node;
    state->tilesetsTail = node;
    state->tilesetsLength += 1;

    return &(node->tileset);
}

TmxTilesetTile *AddTilesetTile(RaytmxState *state)
{
    if (state == NULL) return NULL;

    RaytmxTilesetTileNode *node = (RaytmxTilesetTileNode *)MemAllocZero(sizeof(RaytmxTilesetTileNode));

    if (state->tilesetTilesRoot == NULL) state->tilesetTilesRoot = node;
    else state->tilesetTilesTail->next = node;
    state->tilesetTilesTail = node;
    state->tilesetTilesLength += 1;

    return &(node->tile);
}

TmxAnimationFrame *AddAnimationFrame(RaytmxState *state)
{
    if (state == NULL) return NULL;

    RaytmxAnimationFrameNode *node = (RaytmxAnimationFrameNode *)MemAllocZero(sizeof(RaytmxAnimationFrameNode));

    if (state->animationFramesRoot == NULL) state->animationFramesRoot = node;
    else state->animationFramesTail->next = node;
    state->animationFramesTail = node;
    state->animationFramesLength += 1;

    return &(node->frame);
}

TmxLayer *AddGenericLayer(RaytmxState *state, bool isGroup)
{
    if (state == NULL) return NULL;

    RaytmxLayerNode *node = (RaytmxLayerNode *)MemAllocZero(sizeof(RaytmxLayerNode));

    node->layer.opacity = 1.0;
    node->layer.visible = true;
    node->layer.parallaxX = 1.0;
    node->layer.parallaxY = 1.0;

    if (state->groupNode != NULL)
    {
        node->parent = state->groupNode;

        if (state->groupNode->childrenRoot == NULL) state->groupNode->childrenRoot = node;
        else state->groupNode->childrenTail->next = node;
        state->groupNode->childrenTail = node;
        state->groupNode->childrenLength += 1;
    }
    else
    {

        if (state->layersRoot == NULL) state->layersRoot = node;
        else state->layersTail->next = node;
        state->layersTail = node;
        state->layersLength += 1;
    }

    if (isGroup) state->groupNode = node;

    return &(node->layer);
}

TmxObject *AddObject(RaytmxState *state)
{
    if (state == NULL) return NULL;

    RaytmxObjectNode *node = (RaytmxObjectNode *)MemAllocZero(sizeof(RaytmxObjectNode));

    node->object.visible = true;

    if (state->objectsRoot == NULL) state->objectsRoot = node;
    else state->objectsTail->next = node;
    state->objectsTail = node;
    state->objectsLength += 1;

    return &(node->object);
}

void AppendLayerTo(TmxMap *map, RaytmxLayerNode *groupNode, RaytmxLayerNode *layersRoot, uint32_t layersLength)
{
    if ((map == NULL) || (layersRoot == NULL) || (layersLength == 0)) return;

    TmxLayer *groupLayer = NULL;
    if (groupNode != NULL) groupLayer = &(groupNode->layer);

    TmxLayer *layers = (TmxLayer *)MemAllocZero(sizeof(TmxLayer)*layersLength);

    RaytmxLayerNode *layersIter = layersRoot;
    for (uint32_t i = 0; layersIter != NULL; i++)
    {
        if (layersIter->childrenRoot != NULL)
            AppendLayerTo(map, layersIter, layersIter->childrenRoot, layersIter->childrenLength);
        layers[i] = layersIter->layer;
        layersIter = layersIter->next;
    }

    if (groupLayer != NULL)
    {
        groupLayer->layers = layers;
        groupLayer->layersLength = layersLength;
    }
    else
    {
        map->layers = layers;
        map->layersLength = layersLength;
    }
}

RaytmxCachedTextureNode *LoadCachedTexture(RaytmxState *state, const char *fileName)
{
    if ((state == NULL) || (fileName == NULL)) return NULL;

    RaytmxCachedTextureNode *cachedTextureNode = state->texturesRoot;
    while (cachedTextureNode != NULL)
    {

        if (strcmp(cachedTextureNode->fileName, fileName) == 0) return cachedTextureNode;
        cachedTextureNode = cachedTextureNode->next;
    }

    const char *path = JoinPath(state->documentDirectory, fileName);
    const Texture2D texture = loadTextureOverride? loadTextureOverride(path) : LoadTexture(path);
    if (texture.id == 0)
    {
        TraceLog(LOG_ERROR, "RAYTMX: Unable to load texture \"%s\"", path);
        return NULL;
    }

    cachedTextureNode = (RaytmxCachedTextureNode *)MemAllocZero(sizeof(RaytmxCachedTextureNode));
    cachedTextureNode->fileName = (char *)MemAllocZero((unsigned int)strlen(fileName) + 1);
    StringCopy(cachedTextureNode->fileName, fileName);
    cachedTextureNode->texture = texture;

    if (state->texturesRoot == NULL) state->texturesRoot = cachedTextureNode;
    else
    {

        RaytmxCachedTextureNode *cachedTextureIter = state->texturesRoot;
        while (cachedTextureIter->next != NULL) cachedTextureIter = cachedTextureIter->next;
        cachedTextureIter->next = cachedTextureNode;
    }

    return cachedTextureNode;
}

RaytmxCachedTemplateNode *LoadCachedTemplate(RaytmxState *state, const char *fileName)
{
    if ((state == NULL) || (fileName == NULL)) return NULL;

    RaytmxCachedTemplateNode *cachedTemplateNode = state->templatesRoot;
    while (cachedTemplateNode != NULL)
    {

        if (strcmp(cachedTemplateNode->fileName, fileName) == 0) return cachedTemplateNode;
        cachedTemplateNode = cachedTemplateNode->next;
    }

    const RaytmxObjectTemplate objectTemplate = LoadTX(state, fileName);

    if (!objectTemplate.isSuccess)
    {
        TraceLog(LOG_ERROR, "RAYTMX: Unable to load template \"%s\"", fileName);
        return NULL;
    }

    cachedTemplateNode = (RaytmxCachedTemplateNode *)MemAllocZero(sizeof(RaytmxCachedTemplateNode));
    cachedTemplateNode->fileName = (char *)MemAllocZero((unsigned int)strlen(fileName) + 1);
    StringCopy(cachedTemplateNode->fileName, fileName);
    cachedTemplateNode->objectTemplate = objectTemplate;

    if (objectTemplate.hasTileset)
    {

        RaytmxTilesetNode *tilesetsIter = state->tilesetsRoot;
        bool isNew = true;
        while (tilesetsIter != NULL)
        {

            if (((tilesetsIter->tileset.name != NULL) && (objectTemplate.tileset.name != NULL) &&
                (strcmp(tilesetsIter->tileset.name, objectTemplate.tileset.name) == 0)) ||
                ((tilesetsIter->tileset.source != NULL) && (objectTemplate.tileset.source != NULL) &&
                (strcmp(tilesetsIter->tileset.source, objectTemplate.tileset.source) == 0)))
            {
                isNew = false;
                break;
            }

            tilesetsIter = tilesetsIter->next;
        }

        if (isNew)
        {
            TmxTileset *tileset = AddTileset(state);
            *tileset = objectTemplate.tileset;
        }
    }

    if (state->templatesRoot == NULL) state->templatesRoot = cachedTemplateNode;
    else
    {

        RaytmxCachedTemplateNode *cachedTemplateIter = state->templatesRoot;
        while (cachedTemplateIter->next != NULL) cachedTemplateIter = cachedTemplateIter->next;
        cachedTemplateIter->next = cachedTemplateNode;
    }

    return cachedTemplateNode;
}

Color GetColorFromHexString(const char *hex)
{
    Color color = BLACK;
    if (hex == NULL) return color;

    const size_t length = strlen(hex);

    if (length < 6) return color;

    hex += length - 1;

    char component[] = "\0\0\0";
    for (size_t i = 0; i < length/2; i++)
    {
        component[1] = hex[0];
        hex--;
        component[0] = hex[0];
        hex--;

        switch (i)
        {
            case 0: color.b = (unsigned char)strtoul(component, NULL, 16); break;
            case 1: color.g = (unsigned char)strtoul(component, NULL, 16); break;
            case 2: color.r = (unsigned char)strtoul(component, NULL, 16); break;
            case 3: color.a = (unsigned char)strtoul(component, NULL, 16); break;
        }
    }

    return color;
}

uint32_t GetGid(uint32_t rawGid, bool *flipX, bool *flipY, bool *flipDiag, bool *rotateHexag120)
{

    if (flipX != NULL) *flipX = rawGid & FLIP_FLAG_HORIZONTAL;
    if (flipY != NULL) *flipY = rawGid & FLIP_FLAG_VERTICAL;
    if (flipDiag != NULL) *flipDiag = rawGid & FLIP_FLAG_DIAGONAL;
    if (rotateHexag120 != NULL) *rotateHexag120 = rawGid & FLIP_FLAG_ROTATE_120;

    return rawGid & ~(FLIP_FLAG_HORIZONTAL | FLIP_FLAG_VERTICAL | FLIP_FLAG_DIAGONAL | FLIP_FLAG_ROTATE_120);
}

void *MemAllocZero(unsigned int size)
{
    void *buffer = MemAlloc(size);
    memset(buffer, 0, size);
    return buffer;
}

const char *GetDirectoryPath2(const char *filePath)
{
    static char directoryPath[260] = { ZERO_INIT };
    memset(directoryPath, '\0', 260);
    if (filePath == NULL) return directoryPath;

    size_t length = strlen(filePath);

    if (((length >= 2) && ((filePath[1] == ':') || (filePath[0] == '\\'))) ||
        ((length >= 1) && (filePath[0] == '/')))
    {
        const bool isDirectory = !IsPathFile(filePath);
        StringCopy(directoryPath, filePath);

        if (isDirectory) return directoryPath;
    }
    else StringCopy(directoryPath, JoinPath(GetWorkingDirectory(), filePath));

    length = strlen(directoryPath);
    char *iter = directoryPath + length - 1;

    while ((iter != directoryPath) && (*iter != '\0') && (*iter != '\\') && (*iter != '/')) iter -= 1;
    *(iter + 1) = '\0';
    return directoryPath;
}

const char *JoinPath(const char *prefix, const char *suffix)
{
    static char joinedPath[260] = { ZERO_INIT };
    memset(joinedPath, '\0', 260);
    if ((prefix == NULL) || (suffix == NULL)) return joinedPath;

    StringCopy(joinedPath, prefix);

    const size_t prefixLength = strlen(prefix);
    if ((prefixLength >= 1) && (joinedPath[prefixLength - 1] != '/') && (joinedPath[prefixLength - 1] != '\\'))
#ifdef _WIN32
        joinedPath[prefixLength] = '\\';
#else
        joinedPath[prefixLength] = '/';
#endif

    const char *suffixStart = suffix;
    const size_t suffixLength = strlen(suffix);

    if ((suffixLength >= 2) && (suffix[0] == '.') && ((suffix[1] == '/') || (suffix[1] == '\\'))) suffixStart += 2;

    StringConcatenate(joinedPath, suffixStart);
    return joinedPath;
}

void StringCopy(char *destination, const char *source)
{
    if ((destination == NULL) || (source == NULL) || (destination == source)) return;

#if (!defined _MSC_VER || defined _CRT_SECURE_NO_WARNINGS)

    strcpy(destination, source);
#else

    strcpy_s(destination, strlen(source) + 1, source);
#endif
}

void StringCopyN(char *destination, const char *source, size_t number)
{
    if ((destination == NULL) || (source == NULL) || (destination == source) || (number == 0)) return;

#if (!defined _MSC_VER || defined _CRT_SECURE_NO_WARNINGS)
    strncpy(destination, source, number);
#else
    strncpy_s(destination, number + 1, source, number);
#endif
}

void StringConcatenate(char *destination, const char *source)
{
    if ((destination == NULL) || (source == NULL) || (destination == source)) return;

#if (!defined _MSC_VER || defined _CRT_SECURE_NO_WARNINGS)
    strcat(destination, source);
#else
    strcat_s(destination, strlen(destination) + strlen(source) + 1, source);
#endif
}

#endif

#endif
