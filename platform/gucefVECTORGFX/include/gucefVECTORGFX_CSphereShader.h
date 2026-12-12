/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_VECTORGFX_CSPHERESHADER_H
#define GUCEF_VECTORGFX_CSPHERESHADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHEREMAP_H
#include "gucefVECTORGFX_CSphereMap.h"
#define GUCEF_VECTORGFX_CSPHEREMAP_H
#endif /* GUCEF_VECTORGFX_CSPHEREMAP_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESURFACE_H
#include "gucefVECTORGFX_CSphereSurface.h"
#define GUCEF_VECTORGFX_CSPHERESURFACE_H
#endif /* GUCEF_VECTORGFX_CSPHERESURFACE_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERERECIPE_H
#include "gucefVECTORGFX_CSphereRecipe.h"
#define GUCEF_VECTORGFX_CSPHERERECIPE_H
#endif /* GUCEF_VECTORGFX_CSPHERERECIPE_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREINSTANCE_H
#include "gucefVECTORGFX_CSphereInstance.h"
#define GUCEF_VECTORGFX_CSPHEREINSTANCE_H
#endif /* GUCEF_VECTORGFX_CSPHEREINSTANCE_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H
#include "gucefVECTORGFX_CSphereGpuProgram.h"
#define GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H
#endif /* GUCEF_VECTORGFX_CSPHEREGPUPROGRAM_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREGPUMAPS_H
#include "gucefVECTORGFX_CSphereGpuMaps.h"
#define GUCEF_VECTORGFX_CSPHEREGPUMAPS_H
#endif /* GUCEF_VECTORGFX_CSPHEREGPUMAPS_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREFRAME_H
#include "gucefVECTORGFX_CSphereFrame.h"
#define GUCEF_VECTORGFX_CSPHEREFRAME_H
#endif /* GUCEF_VECTORGFX_CSPHEREFRAME_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#include "gucefVECTORGFX_SDrawingParameterRule.h"
#define GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSphereShadingSettings;

/*-------------------------------------------------------------------------*/

/**
 *  Renders a sphere of a recipe: a lit sphere with its atmosphere, or a glowing sphere with its aura, as a square picture of RGBA pixels at
 *  any size. The channels of the field come from a baked CSphereMap (fast: a frame of an animation) or straight from the field graph
 *  (slow: the reference). Setup() reads the recipe with parameters once; rendering is const and thread safe.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereShader
{
    public:

    CSphereShader( void );
    ~CSphereShader();

    /** Reads the recipe with the parameters of the caller; false (and a logged error) when it is not valid */
    bool Setup( const CSphereRecipe& recipe, const CDrawingParameters& caller );

    bool IsSetup( void ) const;

    const CFieldGraph& GetGraph( void ) const;

    /** The channels a map for this shader holds */
    void GetMapChannels( GUCEF::vector< CORE::CString >& channels ) const;

    bool IsLuminous( void ) const;

    /** The values of a sphere of the seed */
    void MakeInstance( UInt32 seed, CSphereInstance& instance ) const;

    /** The side in pixels of the picture of a sphere of the radius (the disc with its halo or aura): Render() makes this size */
    UInt32 GetPictureSize( Float64 radius, UInt32 supersampling = 0 ) const;

    /** The largest face size GetMapSizeFor() gives */
    static const UInt32 MaxMapSize = 512;

    /** The face size of a map that is fine enough for a sphere of the radius in pixels (a power of 2, at most MaxMapSize) */
    static UInt32 GetMapSizeFor( Float64 radius );

    /** The supersampling Render() uses for a radius when it is given 0: 3 below 12 pixels, 2 below 80, else 1 */
    static UInt32 GetAutoSupersampling( Float64 radius );

    /**
     *  Renders the sphere of the instance with a radius in pixels, turned by 'turn' (0 .. 1 is one turn about its axis), into
     *  'rgba': size x size pixels of 4 bytes, not premultiplied, the centre of the sphere in the centre of the picture. 'map' NULL
     *  samples the field graph itself. 'lightsOn' switches on the lights that need it (needsLightsOn of the recipe).
     */
    bool Render( const CSphereMap* map, const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                 GUCEF::vector< UInt8 >& rgba, UInt32& size ) const;

    /** As Render() but the pixels as premultiplied floats (r, g, b, a), unclamped: for tests and tools */
    bool RenderFloat( const CSphereMap* map, const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                      GUCEF::vector< Float32 >& rgba, UInt32& size ) const;

    /**
     *  Prepares a frame: the instance at the turn and the radius. False when the shader is not set up or the radius is not valid. A
     *  frame that is prepared again for the same radius keeps what depends on the radius alone: keep a frame per sphere that is
     *  drawn over and over.
     */
    bool Prepare( const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling, CSphereFrame& frame ) const;

    /**
     *  Renders the rows [ first, first + count ) of the picture of the frame into 'rgba': count rows of frame.GetSize() pixels of 4
     *  bytes, not premultiplied. Calls for different rows may run on different threads at once: a caller splits a large sphere over
     *  its threads this way.
     */
    bool RenderRows( const CSphereMap* map, const CSphereFrame& frame, UInt32 first, UInt32 count, UInt8* rgba ) const;

    /** As RenderRows() with premultiplied floats (r, g, b, a) */
    bool RenderRowsFloat( const CSphereMap* map, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const;

    /** The height of the grid of a surface for a sphere of the radius: about one texel to a pixel at the middle of the sphere, within 'maxHeight' */
    static UInt32 GetSurfaceHeightFor( Float64 radius, UInt32 maxHeight = CSphereSurface::MaxHeight );

    /** Makes room in the surface for a sphere of that radius; false when the shader is not set up */
    bool SetupSurface( Float64 radius, UInt32 maxHeight, CSphereSurface& surface ) const;

    /**
     *  Bakes the rows [ first, first + count ) of the surface (SetupSurface()) of the instance, for a sphere of the radius, from the map
     *  ( NULL: from the field graph itself, slow ). Different rows may be baked from different threads at once. After all rows are baked
     *  the surface draws the sphere at any turn with PrepareFast() and RenderRowsFast()
     */
    bool BakeSurfaceRows( const CSphereMap* map, const CSphereInstance& instance, Float64 radius, CSphereSurface& surface, UInt32 first, UInt32 count ) const;

    /** As Prepare() for the frame to be drawn from a baked surface */
    bool PrepareFast( const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                      const CSphereSurface& surface, CSphereFrame& frame ) const;

    /** As RenderRows() from a surface: the frame was made by PrepareFast() with it */
    bool RenderRowsFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 first, UInt32 count, UInt8* rgba ) const;

    /** As RenderRowsFloat() from a surface */
    bool RenderRowsFloatFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const;

    /** The program that draws the spheres of this setup on a GPU, the same for all instances; false when the shader is not set up */
    bool GetGpuProgram( CSphereGpuProgram& program ) const;

    /** Packs a map baked for this setup (GetMapChannels()) for the program of GetGpuProgram(); slow: off the thread that draws */
    bool PackGpuMaps( const CSphereMap& map, CSphereGpuMaps& maps ) const;

    /**
     *  The values of the uniforms of GetGpuProgram() to draw the instance, turned and lit as Render() does, from the packed maps. 'radius'
     *  is that of the call of GetPictureSize() whose side the caller draws the picture at, in the units of the caller; the GPU renders
     *  it at the device pixels it covers. 'maxSupersampling' 0 lets the program pick by the radius in device pixels as Render() does, a
     *  number caps it. 'light' NULL: the light of the recipe, else a direction in the view ( x right, y up, z to the viewer).
     *  'side' and 'centre' place the sphere in a square of another side than GetPictureSize(), at least that large, with its centre
     *  'centre' from the left (and the top) edge, both in the units of the caller: to put the centre where the caller needs it, such
     *  as on the centre of a pixel. 0 for both: the side of GetPictureSize() and the centre of Render().
     */
    bool GetGpuValues( const CSphereGpuMaps& maps, const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn,
                       UInt32 maxSupersampling, const Float64* light, GUCEF::vector< Float32 >& values,
                       Float64 side = 0.0, Float64 centre = 0.0 ) const;

    private:

    /** Renders one row of fine (supersampled) pixels of the frame into the work (an SRowWork of the implementation) */
    void RenderFineRow( const CSphereMap* map, const CSphereFrame& frame, UInt32 row, void* work ) const;

    /** Renders one row of fine pixels of the frame from the surface into 'row' ( the fine size of the frame, 4 floats each ) */
    void RenderFineRowFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 row, Float32* pixels ) const;

    /** Makes the per pixel part of the fast way of drawing, for the height of the surface */
    void BuildFastGeometry( CSphereFrame& frame, UInt32 height ) const;

    /** Renders rows of the float picture from the map or from the surface */
    bool RenderRowsFloatFrom( const CSphereMap* map, const CSphereSurface* surface, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const;

    /** Adds the glow of the halo or the aura to the row of fine pixels of the row 'yy' of the frame */
    void AddGlow( const CSphereFrame& frame, UInt32 yy, Float32* row ) const;

    /** Makes what depends on the place of a pixel alone, for the radius of the frame */
    void BuildGeometry( CSphereFrame& frame ) const;

    /** The side of the picture in supersampled pixels for a sphere of that radius in those pixels */
    UInt32 GetFineSize( Float64 fineRadius ) const;

    CSphereShader( const CSphereShader& src );
    CSphereShader& operator=( const CSphereShader& src );

    CSphereShadingSettings* m_settings;
    CFieldGraph m_graph;
    bool m_setup;
    UInt32 m_generation;                    /**< counts the setups: frames made for an earlier one are of no use */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERESHADER_H ? */
