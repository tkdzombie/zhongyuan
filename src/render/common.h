#pragma once
#ifdef __METAL_VERSION__
#include <metal_stdlib>
using namespace metal;
#else
#include <simd/simd.h>
using float2=simd_float2;
using float3=simd_float3;
using float4=simd_float4;
using uint=unsigned int;
#endif

// All scene distances in metres. Y up. Camera looks down -Z at the origin.
enum TexID {
 Plain=0, Basalt, Crag, Slate, Masonry, Ashwood, Teak, Flake, RoofTile, Plaster, Concrete,
 Damask, Rust, Stone, Moss, Cliff, Brick, Plank, Pavement, BronzeOx, Oak, Lava, Marble,
 Taotie, Family, Phoenix, Face, Paper, Letter, Inscription, Frieze, Filigree, Dragon, Ward, LanternGlyph, Seal,
 Facade, Manuscript, CranePaper, Brocade, WoodLattice, EnvMap, Additional, Fabric, HorsePatina, BullPatina, RecordPage, StandardPlate, Cobalt, DayPage, Indigo, TexCount
};
enum ModelID {
 Ordinary=0, Emitter, Lantern, FrameWindow, Apartment, FacadeGlass, Flame,
 Rice, SkinGold, Lace, Carving, Cloth, Plume, Foliage, Vapor, BellLight, Spirit, Thunder, Eye, Liquid,
 Dome, Reflection, RYarn, LightTrail, Screen, PaperArt, UnderSky, FireLine, TrainGlass, ImagePrint, Banner, Charm, PaperCoin, Ceramic, FabricGold, Complexion, RealEye, Robe, WaterGlass, VolumePaper, Silverstrand, LivingHand, TearLens, CarWindow, Earthen, SilkGold, Corundum, Clay, Radicle, EarField, Surge, Lampsilk, Beard, Scales, InnerEye, RitualBone, SunJade, Deluge, GoldLeaf
};
enum EnvID { Outside=0, CityNight=1, DuNight, Morning, Harvest, Tempest, Abyss, Empyrean, NightValley, DawnCity, Lunar, EcoMax };
struct Vtx { float4 pos, normal; }; // packed U,V
struct Object {
    float4 bx, by, bz, origin;     // scaled world basis, texture blend, seed, movement ID, object type
    float4 tint;                   // linear RGB reflectance & texture slice
    float4 param;                  // roughness / metalness / emitted radiance / normal depth
    float4 tile;                   // UV scale & offset
    float4 data;                   // custom shader data
};
struct Lamp {
    float4 pos; // distance clamp
    float4 rgb; // range
};
struct Mote {
    float4 pos;    // radius
    float4 vector; // type
    float4 color;  // opacity
};
#define MAXLIGHTS 32
struct Cone {
    float4 pos, axisX, axisY, axisZ;   // light index, near clip, emitter disk radius, pencil
};
struct World {
    float4 cam, right, up, aim; // time, tan half FOV, aspect, near
    float4 sun, key, dome, soil; // dir & radius, light colour & exposure, ambient sky/ground
    float4 haze, fog, wind, storm;   // base fog, fog layer, advection, bolts
    float4 env, sky, zenith, horizon;
    float4 water, ocean, seaColor;
    float4 grade, lens, film, bloom, filter;
    float4 shC,shX,shY,shZ;
    float4 render, offsets;
    float4 custom[30];
    float4 breath[3], steamPower;
    Cone practical[2];
    Lamp lights[MAXLIGHTS];
    uint nlight;
    uint sample;
    uint pass;
    uint mode;
};
