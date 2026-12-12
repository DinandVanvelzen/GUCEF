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

#ifndef GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H
#define GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESHADER_H
#include "gucefVECTORGFX_CSphereShader.h"
#define GUCEF_VECTORGFX_CSPHERESHADER_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADER_H ? */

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

class CSphereRenderWorker;

/**
 *  Renders spheres (CSphereShader) on worker threads, for a program that draws them every frame and cannot wait for them: the caller asks
 *  for the picture of a sphere at a moment and gets the newest picture that is finished, while the next one is made in the background.
 *
 *  A kind is a recipe with its parameters: its maps (CSphereMap) are baked once per size and shared by all spheres of the kind. A map of
 *  the size a sphere needs is baked when it is first asked for; until it is there the sphere is drawn from a smaller one (a small map is
 *  baked first), so a sphere shows at once and sharpens a moment later. A sphere is a key of the caller: the same key is the same sphere
 *  over time, and it is drawn again when it has turned far enough to be seen, when its radius changes or a better map is ready.
 *
 *  Work is cut in bands of rows: the rows of a picture come before those of a map, so pictures keep coming while a large map bakes. The
 *  maps that are not in use are dropped, least recently used first, when they take more than the budget. Not thread safe itself: call it
 *  from one thread.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereRenderQueue
{
    public:

    /** A finished picture of a sphere */
    class GUCEF_VECTORGFX_PUBLIC_CPP CPicture
    {
        public:

        typedef GUCEF::vector< UInt8 > TByteVector;

        CPicture( void );

        /** Size x size pixels of 4 bytes, not premultiplied */
        void SetPixels( const TByteVector& pixels );

        const TByteVector& GetPixels( void ) const;

        TByteVector& GetPixels( void );

        /** The side of the picture in pixels */
        void SetSize( UInt32 size );

        UInt32 GetSize( void ) const;

        /** The centre of the sphere, in pixels from the left (and top) edge */
        void SetCentre( Float64 centre );

        Float64 GetCentre( void ) const;

        /** The radius it was rendered with */
        void SetRadius( Float64 radius );

        Float64 GetRadius( void ) const;

        /** The turn it was rendered at */
        void SetTurn( Float64 turn );

        Float64 GetTurn( void ) const;

        /** Whether its lights of its own were on */
        void SetLightsOn( bool lightsOn );

        bool AreLightsOn( void ) const;

        /** The kind of the sphere */
        void SetKind( UInt32 kind );

        UInt32 GetKind( void ) const;

        /** The seed of the instance */
        void SetSeed( UInt32 seed );

        UInt32 GetSeed( void ) const;

        /** The face size of the map it was rendered from */
        void SetMapSize( UInt32 mapSize );

        UInt32 GetMapSize( void ) const;

        /** Counts the pictures of the sphere: a new picture has a new serial, 0 is none */
        void SetSerial( UInt32 serial );

        UInt32 GetSerial( void ) const;

        private:

        TByteVector m_pixels;
        UInt32 m_size;
        Float64 m_centre;
        Float64 m_radius;
        Float64 m_turn;
        bool m_lightsOn;
        UInt32 m_kind;
        UInt32 m_seed;
        UInt32 m_mapSize;
        UInt32 m_serial;
    };

    /** 'threads' 0 takes one less than the logical CPUs, at least 1 */
    explicit CSphereRenderQueue( UInt32 threads = 0 );

    ~CSphereRenderQueue();

    /** Adds a kind: the recipe set up with the parameters of the caller. Gives its number, or -1 when the recipe cannot be set up */
    Int32 AddKind( const CSphereRecipe& recipe, const CDrawingParameters& parameters );

    UInt32 GetKindCount( void ) const;

    /** The shader of a kind; NULL for a number that is no kind */
    const CSphereShader* GetShader( UInt32 kind ) const;

    /**
     *  Asks for the picture of the sphere 'sphere' (a key of the caller) of a kind and seed (CSphereShader::MakeInstance()) with a radius
     *  in pixels at a turn. A new picture is started when the last one is finished and this one differs enough. When a newer picture
     *  than 'picture' (by its serial) is finished it is copied into 'picture'. Gives whether 'picture' holds a picture of this kind and
     *  seed, false while the first is being made or for a kind that does not exist.
     */
    bool Request( UInt64 sphere, UInt32 kind, UInt32 seed, Float64 radius, Float64 turn, bool lightsOn, CPicture& picture );

    /**
     *  The maps a GPU draws a sphere of the kind with that radius from (CSphereShader::PackGpuMaps(), GetGpuValues()), instead of
     *  Request() for its picture. Gives the packed maps of the best tier that is ready, as Request() picks one, in 'maps' when they are
     *  better for the radius than those of the face size 'haveFaceSize' the caller already has (0: none); gives whether it did. What
     *  is still missing is baked and packed in the background, a small map first. A tier made for the GPU alone keeps only its packed
     *  maps; a caller that has the maps it needs should stop asking, the queue then drops its copy when the budget is reached.
     */
    bool RequestGpuMaps( UInt32 kind, Float64 radius, UInt32 haveFaceSize, CSphereGpuMaps& maps );

    /**
     *  Starts the bake of the map that a sphere of the kind with that radius will use, so it is there when one is asked for; 'gpu' for
     *  RequestGpuMaps(): the map is packed as well
     */
    void Prebake( UInt32 kind, Float64 radius, bool gpu = false );

    /**
     *  Marks the end of a frame of the caller: spheres that were not asked for in the last 'frames' frames are forgotten (with their
     *  picture) and maps over the budget are dropped
     */
    void EndFrame( UInt32 frames = 120 );

    /** How far (pixels at the equator) a sphere turns before it is drawn again; 0.5 by default */
    void SetMinimumStep( Float64 pixels );

    /**
     *  The largest face size of a map the queue bakes, between 64 and CSphereShader::MaxMapSize (a power of 2): the detail of the
     *  spheres against the memory and the time of the bakes. Set it before the first request
     */
    void SetMaxMapSize( UInt32 size );

    UInt32 GetMaxMapSize( void ) const;

    /**
     *  The most samples per side a picture of the CPU is rendered with: 0 picks by the radius (CSphereShader::GetAutoSupersampling()), a number
     *  caps that. The smoothing of the edge and of fine detail against the work per picture. Set it before the first request
     */
    void SetMaxSupersampling( UInt32 samples );

    /**
     *  Draws the spheres the fast way (CSphereSurface) instead of sampling the channels at every pixel of every picture: a surface is
     *  baked once per sphere in the background (from the map of the sphere), and a picture then takes a few reads per pixel, which
     *  costs a fraction of the work and holds more of it when many spheres turn. The look is near the other way, with less fine detail
     *  in the relief. Off by default; may be changed at any time, spheres are drawn again the new way.
     */
    void SetFastMode( bool fast );

    bool IsFastMode( void ) const;

    /** The bytes the maps may take before unused ones are dropped; 128 MB by default */
    void SetMapBudget( UInt64 bytes );

    UInt64 GetMapBytes( void ) const;

    /** Whether all work asked for is done: for tests and tools that wait for it */
    bool IsIdle( void ) const;

    /** Waits until all work asked for is done, at most 'ms' milliseconds; gives whether it is */
    bool WaitUntilIdle( UInt32 ms ) const;

    UInt32 GetThreadCount( void ) const;

    private:

    friend class CSphereRenderWorker;
    class CKind;
    class CTier;
    class CSphereEntry;
    class CTask;

    typedef GUCEF::vector< CKind* > TKinds;
    typedef GUCEF::map< UInt64, CSphereEntry* > TSpheres;
    typedef GUCEF::vector< CTask > TTasks;
    typedef GUCEF::set< CSphereEntry* > TSphereSet;

    /**
     *  The tier of the kind with that face size, made (and queued for baking) when 'make'. 'gpu': asked for by RequestGpuMaps(), the
     *  tier gets packed; else by Request(), the tier keeps (or bakes again) its map
     */
    CTier* GetTier( CKind& kind, UInt32 size, bool make, bool gpu );

    /**
     *  The best tier that is baked for a sphere that wants that size: that one, else the largest smaller, else the smallest larger.
     *  'gpu': one with packed maps, else one with its map
     */
    CTier* GetBestReadyTier( CKind& kind, UInt32 size, bool gpu ) const;

    void QueueBake( CTier& tier );
    void QueuePack( CTier& tier );

    /** Sets the bytes of the tier from what it holds, in the total */
    void UpdateTierBytes( CTier& tier );

    /** Runs one task, waiting for one at most a while; false when the queue is stopping */
    bool RunTask( CFieldGraph::CScratch& scratch );

    void DropTiersOverBudget( void );

    /** The face size of the map a sphere of the radius wants: that of CSphereShader::GetMapSizeFor() within the maximum */
    UInt32 GetWantedMapSize( Float64 radius ) const;

    /** The supersampling to render a picture of that radius with: 0 for the automatic one */
    UInt32 GetSupersamplingFor( Float64 radius ) const;

    CSphereRenderQueue( const CSphereRenderQueue& src );
    CSphereRenderQueue& operator=( const CSphereRenderQueue& src );

    MT::CMutex m_lock;
    MT::CSemaphore m_work;                  /**< one post per queued task */
    TKinds m_kinds;
    TSpheres m_spheres;
    TSphereSet m_forgotten;                 /**< forgotten while a picture was being made: deleted when it is done */
    TTasks m_renderTasks;                   /**< first come first served, before the bakes */
    TTasks m_bakeTasks;
    UInt32 m_renderNext;
    UInt32 m_bakeNext;
    UInt32 m_running;                       /**< tasks taken and not finished */
    bool m_stopping;
    UInt32 m_frame;
    Float64 m_minimumStep;
    UInt32 m_maxMapSize;
    UInt32 m_maxSupersampling;
    bool m_fast;
    UInt64 m_mapBudget;
    UInt64 m_mapBytes;
    GUCEF::vector< CSphereRenderWorker* > m_workers;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERERENDERQUEUE_H ? */
