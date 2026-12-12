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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERERENDERWORKER_H
#include "gucefVECTORGFX_CSphereRenderWorker.h"
#define GUCEF_VECTORGFX_CSPHERERENDERWORKER_H
#endif /* GUCEF_VECTORGFX_CSPHERERENDERWORKER_H ? */

#include "gucefVECTORGFX_CSphereRenderQueue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The face size of the map that is baked first, so a sphere shows before its own map is there */
const UInt32 CoarseMapSize = 64;

/** Rows of a map per task */
const UInt32 BakeBandRows = 8;

enum ETaskType
{
    TASK_PREPARE = 0,
    TASK_RENDER,
    TASK_BAKE,
    TASK_PACK,
    TASK_SURFACE
};

/** The bytes of packed maps */
UInt64
GetPackedBytes( const CSphereGpuMaps& maps )
{GUCEF_TRACE;

    UInt64 bytes = 0;
    for ( size_t t=0; t<maps.GetTextures().size(); ++t )
        for ( size_t f=0; f<maps.GetTextures()[ t ].size(); ++f )
            if ( !maps.GetTextures()[ t ][ f ].IsNULL() )
                bytes += maps.GetTextures()[ t ][ f ]->GetTotalSizeInBytes();
    return bytes;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A kind of sphere: its shader and the tiers of its maps */
class CSphereRenderQueue::CKind
{
    public:

    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::vector< CTier* > TTierVector;

    CKind( void );

    /** The shader of the kind */
    const CSphereShader& GetShader( void ) const;

    CSphereShader& GetShader( void );

    /** The channels the maps of the kind hold */
    void SetChannels( const TStringVector& channels );

    const TStringVector& GetChannels( void ) const;

    TStringVector& GetChannels( void );

    /** The tiers of the maps, per face size */
    void SetTiers( const TTierVector& tiers );

    const TTierVector& GetTiers( void ) const;

    TTierVector& GetTiers( void );

    private:

    CSphereShader m_shader;
    TStringVector m_channels;
    TTierVector m_tiers;
};

/*-------------------------------------------------------------------------*/

/** A map of a kind at one face size, baked in the background, and its packing for a GPU */
class CSphereRenderQueue::CTier
{
    public:

    CTier( void );

    /** The kind the tier is of */
    void SetKind( CKind* kind );

    CKind* GetKind( void ) const;

    /** The face size of its map */
    void SetSize( UInt32 size );

    UInt32 GetSize( void ) const;

    /** The map */
    const CSphereMap& GetMap( void ) const;

    CSphereMap& GetMap( void );

    /** Bake tasks, and the pack task */
    void SetTasksLeft( UInt32 tasksLeft );

    UInt32 GetTasksLeft( void ) const;

    /** The map is baked */
    void SetReady( bool ready );

    bool IsReady( void ) const;

    void SetFailed( bool failed );

    bool IsFailed( void ) const;

    /** Pictures being rendered from it */
    void SetUsers( UInt32 users );

    UInt32 GetUsers( void ) const;

    void SetLastFrame( UInt32 lastFrame );

    UInt32 GetLastFrame( void ) const;

    void SetBytes( UInt64 bytes );

    UInt64 GetBytes( void ) const;

    /** Asked for by Request(): keeps its map */
    void SetWantedByCpu( bool wantedByCpu );

    bool IsWantedByCpu( void ) const;

    /** Asked for by RequestGpuMaps(): packed when baked */
    void SetWantedByGpu( bool wantedByGpu );

    bool IsWantedByGpu( void ) const;

    void SetPacking( bool packing );

    bool IsPacking( void ) const;

    void SetPacked( bool packed );

    bool IsPacked( void ) const;

    void SetPackFailed( bool packFailed );

    bool HasPackFailed( void ) const;

    /** The maps packed for a GPU */
    void SetPackedMaps( const CSphereGpuMaps& packedMaps );

    const CSphereGpuMaps& GetPackedMaps( void ) const;

    CSphereGpuMaps& GetPackedMaps( void );

    private:

    CKind* m_kind;
    UInt32 m_size;
    CSphereMap m_map;
    UInt32 m_tasksLeft;
    bool m_ready;
    bool m_failed;
    UInt32 m_users;
    UInt32 m_lastFrame;
    UInt64 m_bytes;
    bool m_wantedByCpu;
    bool m_wantedByGpu;
    bool m_packing;
    bool m_packed;
    bool m_packFailed;
    CSphereGpuMaps m_packedMaps;
};

/*-------------------------------------------------------------------------*/

/** A sphere asked for: its instance, the picture being made and the last one made */
class CSphereRenderQueue::CSphereEntry
{
    public:

    typedef GUCEF::vector< UInt8 > TByteVector;

    CSphereEntry( void );

    /** The kind of the sphere */
    void SetKind( UInt32 kind );

    UInt32 GetKind( void ) const;

    void SetSeed( UInt32 seed );

    UInt32 GetSeed( void ) const;

    void SetInstanceMade( bool instanceMade );

    bool IsInstanceMade( void ) const;

    void SetInstance( const CSphereInstance& instance );

    const CSphereInstance& GetInstance( void ) const;

    CSphereInstance& GetInstance( void );

    /** A picture is being made: the job fields and the frame belong to the workers */
    void SetBusy( bool busy );

    bool IsBusy( void ) const;

    /** Forgotten while busy: deleted when the picture is done */
    void SetForgotten( bool forgotten );

    bool IsForgotten( void ) const;

    void SetJobTier( CTier* jobTier );

    CTier* GetJobTier( void ) const;

    void SetJobRadius( Float64 jobRadius );

    Float64 GetJobRadius( void ) const;

    void SetJobTurn( Float64 jobTurn );

    Float64 GetJobTurn( void ) const;

    void SetJobLightsOn( bool jobLightsOn );

    bool AreJobLightsOn( void ) const;

    void SetFrame( const CSphereFrame& frame );

    const CSphereFrame& GetFrame( void ) const;

    CSphereFrame& GetFrame( void );

    void SetWork( const TByteVector& work );

    const TByteVector& GetWork( void ) const;

    TByteVector& GetWork( void );

    void SetBandsLeft( UInt32 bandsLeft );

    UInt32 GetBandsLeft( void ) const;

    void SetSerials( UInt32 serials );

    UInt32 GetSerials( void ) const;

    /** The last picture */
    void SetDone( const CPicture& done );

    const CPicture& GetDone( void ) const;

    CPicture& GetDone( void );

    void SetLastFrame( UInt32 lastFrame );

    UInt32 GetLastFrame( void ) const;

    /** The picture is made from the surface */
    void SetJobFast( bool jobFast );

    bool IsJobFast( void ) const;

    /** The last picture was made from the surface */
    void SetDoneFast( bool doneFast );

    bool IsDoneFast( void ) const;

    /** For the fast way: baked from the instance and the map of the tier of the surface tier */
    const CSphereSurface& GetSurface( void ) const;

    CSphereSurface& GetSurface( void );

    void SetSurfaceReady( bool surfaceReady );

    bool IsSurfaceReady( void ) const;

    /** Cannot be made: the sphere is drawn the other way */
    void SetSurfaceFailed( bool surfaceFailed );

    bool HasSurfaceFailed( void ) const;

    /** No band of the bake that runs failed */
    void SetSurfaceOk( bool surfaceOk );

    bool IsSurfaceOk( void ) const;

    void SetSurfaceTier( UInt32 surfaceTier );

    UInt32 GetSurfaceTier( void ) const;

    private:

    UInt32 m_kind;
    UInt32 m_seed;
    bool m_instanceMade;
    CSphereInstance m_instance;
    bool m_busy;
    bool m_forgotten;
    CTier* m_jobTier;
    Float64 m_jobRadius;
    Float64 m_jobTurn;
    bool m_jobLightsOn;
    CSphereFrame m_frame;
    TByteVector m_work;
    UInt32 m_bandsLeft;
    UInt32 m_serials;
    CPicture m_done;
    UInt32 m_lastFrame;
    bool m_jobFast;
    bool m_doneFast;
    CSphereSurface m_surface;
    bool m_surfaceReady;
    bool m_surfaceFailed;
    bool m_surfaceOk;
    UInt32 m_surfaceTier;
};

/*-------------------------------------------------------------------------*/

/** A task for the workers: prepare, render or bake a part, pack, or bake a surface */
class CSphereRenderQueue::CTask
{
    public:

    CTask( void );

    void SetType( UInt32 type );

    UInt32 GetType( void ) const;

    void SetSphere( CSphereEntry* sphere );

    CSphereEntry* GetSphere( void ) const;

    void SetTier( CTier* tier );

    CTier* GetTier( void ) const;

    void SetFace( UInt32 face );

    UInt32 GetFace( void ) const;

    void SetFirst( UInt32 first );

    UInt32 GetFirst( void ) const;

    void SetCount( UInt32 count );

    UInt32 GetCount( void ) const;

    private:

    UInt32 m_type;
    CSphereEntry* m_sphere;
    CTier* m_tier;
    UInt32 m_face;
    UInt32 m_first;
    UInt32 m_count;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereRenderQueue::CPicture::CPicture( void )
    : m_pixels(  )
    , m_size( 0 )
    , m_centre( 0.0 )
    , m_radius( 0.0 )
    , m_turn( 0.0 )
    , m_lightsOn( false )
    , m_kind( 0 )
    , m_seed( 0 )
    , m_mapSize( 0 )
    , m_serial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetPixels( const TByteVector& pixels )
{GUCEF_TRACE;

    m_pixels = pixels;
}

/*-------------------------------------------------------------------------*/

const CSphereRenderQueue::CPicture::TByteVector&
CSphereRenderQueue::CPicture::GetPixels( void ) const
{GUCEF_TRACE;

    return m_pixels;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CPicture::TByteVector&
CSphereRenderQueue::CPicture::GetPixels( void )
{GUCEF_TRACE;

    return m_pixels;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetSize( UInt32 size )
{GUCEF_TRACE;

    m_size = size;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CPicture::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetCentre( Float64 centre )
{GUCEF_TRACE;

    m_centre = centre;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereRenderQueue::CPicture::GetCentre( void ) const
{GUCEF_TRACE;

    return m_centre;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetRadius( Float64 radius )
{GUCEF_TRACE;

    m_radius = radius;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereRenderQueue::CPicture::GetRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetTurn( Float64 turn )
{GUCEF_TRACE;

    m_turn = turn;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereRenderQueue::CPicture::GetTurn( void ) const
{GUCEF_TRACE;

    return m_turn;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetLightsOn( bool lightsOn )
{GUCEF_TRACE;

    m_lightsOn = lightsOn;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CPicture::AreLightsOn( void ) const
{GUCEF_TRACE;

    return m_lightsOn;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetKind( UInt32 kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CPicture::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_seed = seed;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CPicture::GetSeed( void ) const
{GUCEF_TRACE;

    return m_seed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetMapSize( UInt32 mapSize )
{GUCEF_TRACE;

    m_mapSize = mapSize;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CPicture::GetMapSize( void ) const
{GUCEF_TRACE;

    return m_mapSize;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CPicture::SetSerial( UInt32 serial )
{GUCEF_TRACE;

    m_serial = serial;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CPicture::GetSerial( void ) const
{GUCEF_TRACE;

    return m_serial;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CKind::CKind( void )
    : m_shader(  )
    , m_channels(  )
    , m_tiers(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CSphereShader&
CSphereRenderQueue::CKind::GetShader( void ) const
{GUCEF_TRACE;

    return m_shader;
}

/*-------------------------------------------------------------------------*/

CSphereShader&
CSphereRenderQueue::CKind::GetShader( void )
{GUCEF_TRACE;

    return m_shader;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CKind::SetChannels( const TStringVector& channels )
{GUCEF_TRACE;

    m_channels = channels;
}

/*-------------------------------------------------------------------------*/

const CSphereRenderQueue::CKind::TStringVector&
CSphereRenderQueue::CKind::GetChannels( void ) const
{GUCEF_TRACE;

    return m_channels;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CKind::TStringVector&
CSphereRenderQueue::CKind::GetChannels( void )
{GUCEF_TRACE;

    return m_channels;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CKind::SetTiers( const TTierVector& tiers )
{GUCEF_TRACE;

    m_tiers = tiers;
}

/*-------------------------------------------------------------------------*/

const CSphereRenderQueue::CKind::TTierVector&
CSphereRenderQueue::CKind::GetTiers( void ) const
{GUCEF_TRACE;

    return m_tiers;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CKind::TTierVector&
CSphereRenderQueue::CKind::GetTiers( void )
{GUCEF_TRACE;

    return m_tiers;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTier::CTier( void )
    : m_kind( GUCEF_NULL )
    , m_size( 0 )
    , m_map(  )
    , m_tasksLeft( 0 )
    , m_ready( false )
    , m_failed( false )
    , m_users( 0 )
    , m_lastFrame( 0 )
    , m_bytes( 0 )
    , m_wantedByCpu( false )
    , m_wantedByGpu( false )
    , m_packing( false )
    , m_packed( false )
    , m_packFailed( false )
    , m_packedMaps(  )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetKind( CKind* kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CKind*
CSphereRenderQueue::CTier::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetSize( UInt32 size )
{GUCEF_TRACE;

    m_size = size;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTier::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

const CSphereMap&
CSphereRenderQueue::CTier::GetMap( void ) const
{GUCEF_TRACE;

    return m_map;
}

/*-------------------------------------------------------------------------*/

CSphereMap&
CSphereRenderQueue::CTier::GetMap( void )
{GUCEF_TRACE;

    return m_map;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetTasksLeft( UInt32 tasksLeft )
{GUCEF_TRACE;

    m_tasksLeft = tasksLeft;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTier::GetTasksLeft( void ) const
{GUCEF_TRACE;

    return m_tasksLeft;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetReady( bool ready )
{GUCEF_TRACE;

    m_ready = ready;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsReady( void ) const
{GUCEF_TRACE;

    return m_ready;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetFailed( bool failed )
{GUCEF_TRACE;

    m_failed = failed;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsFailed( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetUsers( UInt32 users )
{GUCEF_TRACE;

    m_users = users;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTier::GetUsers( void ) const
{GUCEF_TRACE;

    return m_users;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetLastFrame( UInt32 lastFrame )
{GUCEF_TRACE;

    m_lastFrame = lastFrame;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTier::GetLastFrame( void ) const
{GUCEF_TRACE;

    return m_lastFrame;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetBytes( UInt64 bytes )
{GUCEF_TRACE;

    m_bytes = bytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CSphereRenderQueue::CTier::GetBytes( void ) const
{GUCEF_TRACE;

    return m_bytes;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetWantedByCpu( bool wantedByCpu )
{GUCEF_TRACE;

    m_wantedByCpu = wantedByCpu;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsWantedByCpu( void ) const
{GUCEF_TRACE;

    return m_wantedByCpu;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetWantedByGpu( bool wantedByGpu )
{GUCEF_TRACE;

    m_wantedByGpu = wantedByGpu;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsWantedByGpu( void ) const
{GUCEF_TRACE;

    return m_wantedByGpu;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetPacking( bool packing )
{GUCEF_TRACE;

    m_packing = packing;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsPacking( void ) const
{GUCEF_TRACE;

    return m_packing;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetPacked( bool packed )
{GUCEF_TRACE;

    m_packed = packed;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::IsPacked( void ) const
{GUCEF_TRACE;

    return m_packed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetPackFailed( bool packFailed )
{GUCEF_TRACE;

    m_packFailed = packFailed;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CTier::HasPackFailed( void ) const
{GUCEF_TRACE;

    return m_packFailed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTier::SetPackedMaps( const CSphereGpuMaps& packedMaps )
{GUCEF_TRACE;

    m_packedMaps = packedMaps;
}

/*-------------------------------------------------------------------------*/

const CSphereGpuMaps&
CSphereRenderQueue::CTier::GetPackedMaps( void ) const
{GUCEF_TRACE;

    return m_packedMaps;
}

/*-------------------------------------------------------------------------*/

CSphereGpuMaps&
CSphereRenderQueue::CTier::GetPackedMaps( void )
{GUCEF_TRACE;

    return m_packedMaps;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CSphereEntry::CSphereEntry( void )
    : m_kind( 0 )
    , m_seed( 0 )
    , m_instanceMade( false )
    , m_instance(  )
    , m_busy( false )
    , m_forgotten( false )
    , m_jobTier( GUCEF_NULL )
    , m_jobRadius( 0.0 )
    , m_jobTurn( 0.0 )
    , m_jobLightsOn( false )
    , m_frame(  )
    , m_work(  )
    , m_bandsLeft( 0 )
    , m_serials( 0 )
    , m_done(  )
    , m_lastFrame( 0 )
    , m_jobFast( false )
    , m_doneFast( false )
    , m_surface(  )
    , m_surfaceReady( false )
    , m_surfaceFailed( false )
    , m_surfaceOk( true )
    , m_surfaceTier( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetKind( UInt32 kind )
{GUCEF_TRACE;

    m_kind = kind;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSeed( UInt32 seed )
{GUCEF_TRACE;

    m_seed = seed;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetSeed( void ) const
{GUCEF_TRACE;

    return m_seed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetInstanceMade( bool instanceMade )
{GUCEF_TRACE;

    m_instanceMade = instanceMade;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsInstanceMade( void ) const
{GUCEF_TRACE;

    return m_instanceMade;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetInstance( const CSphereInstance& instance )
{GUCEF_TRACE;

    m_instance = instance;
}

/*-------------------------------------------------------------------------*/

const CSphereInstance&
CSphereRenderQueue::CSphereEntry::GetInstance( void ) const
{GUCEF_TRACE;

    return m_instance;
}

/*-------------------------------------------------------------------------*/

CSphereInstance&
CSphereRenderQueue::CSphereEntry::GetInstance( void )
{GUCEF_TRACE;

    return m_instance;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetBusy( bool busy )
{GUCEF_TRACE;

    m_busy = busy;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsBusy( void ) const
{GUCEF_TRACE;

    return m_busy;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetForgotten( bool forgotten )
{GUCEF_TRACE;

    m_forgotten = forgotten;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsForgotten( void ) const
{GUCEF_TRACE;

    return m_forgotten;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetJobTier( CTier* jobTier )
{GUCEF_TRACE;

    m_jobTier = jobTier;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTier*
CSphereRenderQueue::CSphereEntry::GetJobTier( void ) const
{GUCEF_TRACE;

    return m_jobTier;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetJobRadius( Float64 jobRadius )
{GUCEF_TRACE;

    m_jobRadius = jobRadius;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereRenderQueue::CSphereEntry::GetJobRadius( void ) const
{GUCEF_TRACE;

    return m_jobRadius;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetJobTurn( Float64 jobTurn )
{GUCEF_TRACE;

    m_jobTurn = jobTurn;
}

/*-------------------------------------------------------------------------*/

Float64
CSphereRenderQueue::CSphereEntry::GetJobTurn( void ) const
{GUCEF_TRACE;

    return m_jobTurn;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetJobLightsOn( bool jobLightsOn )
{GUCEF_TRACE;

    m_jobLightsOn = jobLightsOn;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::AreJobLightsOn( void ) const
{GUCEF_TRACE;

    return m_jobLightsOn;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetFrame( const CSphereFrame& frame )
{GUCEF_TRACE;

    m_frame = frame;
}

/*-------------------------------------------------------------------------*/

const CSphereFrame&
CSphereRenderQueue::CSphereEntry::GetFrame( void ) const
{GUCEF_TRACE;

    return m_frame;
}

/*-------------------------------------------------------------------------*/

CSphereFrame&
CSphereRenderQueue::CSphereEntry::GetFrame( void )
{GUCEF_TRACE;

    return m_frame;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetWork( const TByteVector& work )
{GUCEF_TRACE;

    m_work = work;
}

/*-------------------------------------------------------------------------*/

const CSphereRenderQueue::CSphereEntry::TByteVector&
CSphereRenderQueue::CSphereEntry::GetWork( void ) const
{GUCEF_TRACE;

    return m_work;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CSphereEntry::TByteVector&
CSphereRenderQueue::CSphereEntry::GetWork( void )
{GUCEF_TRACE;

    return m_work;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetBandsLeft( UInt32 bandsLeft )
{GUCEF_TRACE;

    m_bandsLeft = bandsLeft;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetBandsLeft( void ) const
{GUCEF_TRACE;

    return m_bandsLeft;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSerials( UInt32 serials )
{GUCEF_TRACE;

    m_serials = serials;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetSerials( void ) const
{GUCEF_TRACE;

    return m_serials;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetDone( const CPicture& done )
{GUCEF_TRACE;

    m_done = done;
}

/*-------------------------------------------------------------------------*/

const CSphereRenderQueue::CPicture&
CSphereRenderQueue::CSphereEntry::GetDone( void ) const
{GUCEF_TRACE;

    return m_done;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CPicture&
CSphereRenderQueue::CSphereEntry::GetDone( void )
{GUCEF_TRACE;

    return m_done;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetLastFrame( UInt32 lastFrame )
{GUCEF_TRACE;

    m_lastFrame = lastFrame;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetLastFrame( void ) const
{GUCEF_TRACE;

    return m_lastFrame;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetJobFast( bool jobFast )
{GUCEF_TRACE;

    m_jobFast = jobFast;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsJobFast( void ) const
{GUCEF_TRACE;

    return m_jobFast;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetDoneFast( bool doneFast )
{GUCEF_TRACE;

    m_doneFast = doneFast;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsDoneFast( void ) const
{GUCEF_TRACE;

    return m_doneFast;
}

/*-------------------------------------------------------------------------*/

const CSphereSurface&
CSphereRenderQueue::CSphereEntry::GetSurface( void ) const
{GUCEF_TRACE;

    return m_surface;
}

/*-------------------------------------------------------------------------*/

CSphereSurface&
CSphereRenderQueue::CSphereEntry::GetSurface( void )
{GUCEF_TRACE;

    return m_surface;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSurfaceReady( bool surfaceReady )
{GUCEF_TRACE;

    m_surfaceReady = surfaceReady;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsSurfaceReady( void ) const
{GUCEF_TRACE;

    return m_surfaceReady;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSurfaceFailed( bool surfaceFailed )
{GUCEF_TRACE;

    m_surfaceFailed = surfaceFailed;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::HasSurfaceFailed( void ) const
{GUCEF_TRACE;

    return m_surfaceFailed;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSurfaceOk( bool surfaceOk )
{GUCEF_TRACE;

    m_surfaceOk = surfaceOk;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::CSphereEntry::IsSurfaceOk( void ) const
{GUCEF_TRACE;

    return m_surfaceOk;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CSphereEntry::SetSurfaceTier( UInt32 surfaceTier )
{GUCEF_TRACE;

    m_surfaceTier = surfaceTier;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CSphereEntry::GetSurfaceTier( void ) const
{GUCEF_TRACE;

    return m_surfaceTier;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTask::CTask( void )
    : m_type( TASK_PREPARE )
    , m_sphere( GUCEF_NULL )
    , m_tier( GUCEF_NULL )
    , m_face( 0 )
    , m_first( 0 )
    , m_count( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetType( UInt32 type )
{GUCEF_TRACE;

    m_type = type;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTask::GetType( void ) const
{GUCEF_TRACE;

    return m_type;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetSphere( CSphereEntry* sphere )
{GUCEF_TRACE;

    m_sphere = sphere;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CSphereEntry*
CSphereRenderQueue::CTask::GetSphere( void ) const
{GUCEF_TRACE;

    return m_sphere;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetTier( CTier* tier )
{GUCEF_TRACE;

    m_tier = tier;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTier*
CSphereRenderQueue::CTask::GetTier( void ) const
{GUCEF_TRACE;

    return m_tier;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetFace( UInt32 face )
{GUCEF_TRACE;

    m_face = face;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTask::GetFace( void ) const
{GUCEF_TRACE;

    return m_face;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetFirst( UInt32 first )
{GUCEF_TRACE;

    m_first = first;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTask::GetFirst( void ) const
{GUCEF_TRACE;

    return m_first;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::CTask::SetCount( UInt32 count )
{GUCEF_TRACE;

    m_count = count;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::CTask::GetCount( void ) const
{GUCEF_TRACE;

    return m_count;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CSphereRenderQueue( UInt32 threads )
    : m_lock()
    , m_work( 0 )
    , m_kinds()
    , m_spheres()
    , m_forgotten()
    , m_renderTasks()
    , m_bakeTasks()
    , m_renderNext( 0 )
    , m_bakeNext( 0 )
    , m_running( 0 )
    , m_stopping( false )
    , m_frame( 1 )
    , m_minimumStep( 0.5 )
    , m_maxMapSize( CSphereShader::MaxMapSize )
    , m_maxSupersampling( 0 )
    , m_fast( false )
    , m_mapBudget( 128 * 1024 * 1024 )
    , m_mapBytes( 0 )
    , m_workers()
{GUCEF_TRACE;

    if ( 0 == threads )
    {
        const UInt32 cpus = CORE::GetLogicalCPUCount();
        threads = cpus > 1 ? cpus - 1 : 1;
    }
    for ( UInt32 t=0; t<threads; ++t )
    {
        CSphereRenderWorker* worker = GUCEF_NEW CSphereRenderWorker( *this );
        if ( !worker->Activate( GUCEF_NULL, 0, 0 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:SphereRenderQueue: Cannot start a worker thread" );
            GUCEF_DELETE worker;
            continue;
        }
        m_workers.push_back( worker );
    }
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::~CSphereRenderQueue()
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_stopping = true;
    }
    for ( size_t t=0; t<m_workers.size(); ++t )
        m_work.Post();
    for ( size_t t=0; t<m_workers.size(); ++t )
    {
        m_workers[ t ]->Deactivate( false, true );
        GUCEF_DELETE m_workers[ t ];
    }
    m_workers.clear();

    for ( TSpheres::iterator i = m_spheres.begin(); i != m_spheres.end(); ++i )
        GUCEF_DELETE (*i).second;
    m_spheres.clear();
    for ( TSphereSet::iterator i = m_forgotten.begin(); i != m_forgotten.end(); ++i )
        GUCEF_DELETE (*i);
    m_forgotten.clear();
    for ( size_t k=0; k<m_kinds.size(); ++k )
    {
        for ( size_t t=0; t<m_kinds[ k ]->GetTiers().size(); ++t )
            GUCEF_DELETE m_kinds[ k ]->GetTiers()[ t ];
        GUCEF_DELETE m_kinds[ k ];
    }
    m_kinds.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::GetThreadCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_workers.size();
}

/*-------------------------------------------------------------------------*/

Int32
CSphereRenderQueue::AddKind( const CSphereRecipe& recipe, const CDrawingParameters& parameters )
{GUCEF_TRACE;

    CKind* kind = GUCEF_NEW CKind();
    if ( !kind->GetShader().Setup( recipe, parameters ) )
    {
        GUCEF_DELETE kind;
        return -1;
    }
    kind->GetShader().GetMapChannels( kind->GetChannels() );
    MT::CScopeMutex lock( m_lock );
    m_kinds.push_back( kind );
    return (Int32) m_kinds.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::GetKindCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_kinds.size();
}

/*-------------------------------------------------------------------------*/

const CSphereShader*
CSphereRenderQueue::GetShader( UInt32 kind ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return kind < m_kinds.size() ? &m_kinds[ kind ]->GetShader() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::SetMinimumStep( Float64 pixels )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_minimumStep = pixels > 0.0 ? pixels : 0.0;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::SetMaxMapSize( UInt32 size )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxMapSize = size < CoarseMapSize ? CoarseMapSize : ( size > CSphereShader::MaxMapSize ? CSphereShader::MaxMapSize : size );
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::GetMaxMapSize( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_maxMapSize;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::SetFastMode( bool fast )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_fast = fast;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::IsFastMode( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_fast;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::SetMaxSupersampling( UInt32 samples )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_maxSupersampling = samples;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::GetWantedMapSize( Float64 radius ) const
{GUCEF_TRACE;

    const UInt32 wanted = CSphereShader::GetMapSizeFor( radius );
    return wanted > m_maxMapSize ? m_maxMapSize : wanted;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereRenderQueue::GetSupersamplingFor( Float64 radius ) const
{GUCEF_TRACE;

    if ( 0 == m_maxSupersampling )
        return 0;
    const UInt32 automatic = CSphereShader::GetAutoSupersampling( radius );
    return automatic > m_maxSupersampling ? m_maxSupersampling : automatic;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::SetMapBudget( UInt64 bytes )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_mapBudget = bytes;
}

/*-------------------------------------------------------------------------*/

UInt64
CSphereRenderQueue::GetMapBytes( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_mapBytes;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::UpdateTierBytes( CTier& tier )
{GUCEF_TRACE;

    m_mapBytes -= tier.GetBytes();
    tier.SetBytes( tier.GetMap().GetByteSize() + GetPackedBytes( tier.GetPackedMaps() ) );
    m_mapBytes += tier.GetBytes();
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTier*
CSphereRenderQueue::GetTier( CKind& kind, UInt32 size, bool make, bool gpu )
{GUCEF_TRACE;

    CTier* tier = GUCEF_NULL;
    for ( size_t t=0; t<kind.GetTiers().size(); ++t )
        if ( kind.GetTiers()[ t ]->GetSize() == size )
        {
            tier = kind.GetTiers()[ t ];
            break;
        }
    if ( GUCEF_NULL == tier )
    {
        if ( !make )
            return GUCEF_NULL;
        tier = GUCEF_NEW CTier();
        tier->SetKind( &kind );
        tier->SetSize( size );
        tier->SetLastFrame( m_frame );
        tier->SetWantedByCpu( !gpu );
        tier->SetWantedByGpu( gpu );
        if ( !tier->GetMap().Setup( size, kind.GetChannels() ) )
        {
            // a shader without map channels: nothing to bake, the map is not needed
            tier->SetReady( true );
        }
        kind.GetTiers().push_back( tier );
        UpdateTierBytes( *tier );
        if ( tier->IsReady() )
        {
            if ( gpu )
                QueuePack( *tier );
        }
        else
            QueueBake( *tier );
        return tier;
    }
    if ( !make || tier->IsFailed() )
        return tier;

    if ( gpu && !tier->IsWantedByGpu() )
    {
        // a map of the CPU that the GPU wants too: packed when it is baked, at once when it is
        tier->SetWantedByGpu( true );
        if ( tier->IsReady() && 0 == tier->GetTasksLeft() )
            QueuePack( *tier );
    }
    if ( !gpu && !tier->IsWantedByCpu() )
    {
        tier->SetWantedByCpu( true );
        if ( !tier->IsReady() && 0 == tier->GetTasksLeft() && 0 == tier->GetMap().GetFaceSize() )
        {
            // its map went when it was packed: baked again
            if ( tier->GetMap().Setup( size, kind.GetChannels() ) )
            {
                UpdateTierBytes( *tier );
                QueueBake( *tier );
            }
            else
                tier->SetReady( true );
        }
    }
    return tier;
}

/*-------------------------------------------------------------------------*/

CSphereRenderQueue::CTier*
CSphereRenderQueue::GetBestReadyTier( CKind& kind, UInt32 size, bool gpu ) const
{GUCEF_TRACE;

    CTier* below = GUCEF_NULL;
    CTier* above = GUCEF_NULL;
    for ( size_t t=0; t<kind.GetTiers().size(); ++t )
    {
        CTier* tier = kind.GetTiers()[ t ];
        if ( gpu ? !tier->IsPacked() : !tier->IsReady() )
            continue;
        if ( tier->GetSize() == size )
            return tier;
        if ( tier->GetSize() < size && ( GUCEF_NULL == below || tier->GetSize() > below->GetSize() ) )
            below = tier;
        if ( tier->GetSize() > size && ( GUCEF_NULL == above || tier->GetSize() < above->GetSize() ) )
            above = tier;
    }
    return GUCEF_NULL != below ? below : above;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::QueueBake( CTier& tier )
{GUCEF_TRACE;

    const UInt32 rows = tier.GetMap().GetRowCount();
    UInt32 tasks = 0;
    for ( UInt32 face=0; face<6; ++face )
        for ( UInt32 first=0; first<rows; first+=BakeBandRows )
        {
            CTask task;
            task.SetType( TASK_BAKE );
            task.SetTier( &tier );
            task.SetFace( face );
            task.SetFirst( first );
            task.SetCount( first + BakeBandRows <= rows ? BakeBandRows : rows - first );
            m_bakeTasks.push_back( task );
            ++tasks;
        }
    tier.SetTasksLeft( tasks );
    for ( UInt32 t=0; t<tasks; ++t )
        m_work.Post();
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::QueuePack( CTier& tier )
{GUCEF_TRACE;

    if ( tier.IsPacking() || tier.IsPacked() || tier.HasPackFailed() )
        return;
    CTask task;
    task.SetType( TASK_PACK );
    task.SetTier( &tier );
    m_bakeTasks.push_back( task );
    tier.SetPacking( true );
    tier.SetTasksLeft( tier.GetTasksLeft() + 1 );
    m_work.Post();
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::Request( UInt64 sphere, UInt32 kind, UInt32 seed, Float64 radius, Float64 turn, bool lightsOn, CPicture& picture )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( kind >= m_kinds.size() || !( radius > 0.0 ) || m_workers.empty() )
        return false;
    CKind& k = *m_kinds[ kind ];

    CSphereEntry* s = GUCEF_NULL;
    TSpheres::iterator found = m_spheres.find( sphere );
    if ( found == m_spheres.end() )
    {
        s = GUCEF_NEW CSphereEntry();
        m_spheres[ sphere ] = s;
    }
    else
        s = (*found).second;
    s->SetLastFrame( m_frame );
    if ( !s->IsBusy() && ( !s->IsInstanceMade() || s->GetKind() != kind || s->GetSeed() != seed ) )
    {
        s->SetKind( kind );
        s->SetSeed( seed );
        k.GetShader().MakeInstance( seed, s->GetInstance() );
        s->SetInstanceMade( true );
        s->SetSurfaceReady( false );
        s->SetSurfaceFailed( false );
    }

    // the map it should have; a small one is baked first when there is none yet
    const UInt32 wanted = GetWantedMapSize( radius );
    CTier* best = GetBestReadyTier( k, wanted, false );
    if ( GUCEF_NULL == best || best->GetSize() != wanted )
    {
        if ( GUCEF_NULL == best && wanted > CoarseMapSize )
            GetTier( k, CoarseMapSize, true, false );
        GetTier( k, wanted, true, false )->SetLastFrame( m_frame );
    }
    if ( GUCEF_NULL != best )
        best->SetLastFrame( m_frame );

    if ( !s->IsBusy() && GUCEF_NULL != best && s->GetKind() == kind && s->GetSeed() == seed )
    {
        const bool fast = m_fast && !s->HasSurfaceFailed();
        const UInt32 surfaceHeight = fast ? CSphereShader::GetSurfaceHeightFor( radius, 2 * m_maxMapSize ) : 0;
        if ( fast && ( !s->IsSurfaceReady() || s->GetSurface().GetHeight() < surfaceHeight || s->GetSurface().GetHeight() > 2 * surfaceHeight || s->GetSurfaceTier() < best->GetSize() ) )
        {
            // the surface first: from the map that is best now, in bands, before the pictures that follow from it
            if ( k.GetShader().SetupSurface( radius, 2 * m_maxMapSize, s->GetSurface() ) )
            {
                s->SetBusy( true );
                s->SetJobFast( true );
                s->SetJobTier( best );
                best->SetUsers( best->GetUsers() + 1 );
                s->SetJobRadius( radius );
                s->SetSurfaceReady( false );
                s->SetSurfaceOk( true );
                s->SetSurfaceTier( best->GetSize() );
                const UInt32 rows = s->GetSurface().GetHeight();
                const UInt32 threads = m_workers.empty() ? 1 : (UInt32) m_workers.size();
                UInt32 band = ( rows + 2 * threads - 1 ) / ( 2 * threads );
                if ( band < 4 )
                    band = 4;
                s->SetBandsLeft( 0 );
                for ( UInt32 first=0; first<rows; first+=band )
                {
                    CTask task;
                    task.SetType( TASK_SURFACE );
                    task.SetSphere( s );
                    task.SetFirst( first );
                    task.SetCount( first + band <= rows ? band : rows - first );
                    m_renderTasks.push_back( task );
                    s->SetBandsLeft( s->GetBandsLeft() + 1 );
                    m_work.Post();
                }
            }
            else
                s->SetSurfaceFailed( true );
        }
        else
        {
            const CPicture& done = s->GetDone();
            const UInt32 madeFrom = fast ? s->GetSurfaceTier() : best->GetSize();
            bool again = 0 == done.GetSerial() || done.GetKind() != kind || done.GetSeed() != seed || done.GetRadius() != radius || done.AreLightsOn() != lightsOn || done.GetMapSize() != madeFrom || s->IsDoneFast() != fast;
            if ( !again )
            {
                // how far the equator moved since that picture, the shorter way round
                Float64 step = turn - done.GetTurn();
                step -= floor( step );
                if ( step > 0.5 )
                    step = 1.0 - step;
                again = step * 2.0 * 3.14159265358979323846 * radius >= m_minimumStep;
            }
            if ( again )
            {
                s->SetBusy( true );
                s->SetJobFast( fast );
                s->SetJobTier( best );
                best->SetUsers( best->GetUsers() + 1 );
                s->SetJobRadius( radius );
                s->SetJobTurn( turn );
                s->SetJobLightsOn( lightsOn );
                CTask task;
                task.SetType( TASK_PREPARE );
                task.SetSphere( s );
                m_renderTasks.push_back( task );
                m_work.Post();
            }
        }
    }

    if ( 0 != s->GetDone().GetSerial() && s->GetDone().GetSerial() != picture.GetSerial() )
        picture = s->GetDone();
    return 0 != picture.GetSerial() && picture.GetKind() == kind && picture.GetSeed() == seed;
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::RequestGpuMaps( UInt32 kind, Float64 radius, UInt32 haveFaceSize, CSphereGpuMaps& maps )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( kind >= m_kinds.size() || !( radius > 0.0 ) || m_workers.empty() )
        return false;
    CKind& k = *m_kinds[ kind ];
    const UInt32 wanted = GetWantedMapSize( radius );
    if ( 0 != haveFaceSize && haveFaceSize >= wanted )
        return false;                   // what the caller has is enough: a larger map only sharpens it, through its levels

    CTier* best = GetBestReadyTier( k, wanted, true );
    if ( GUCEF_NULL == best || best->GetSize() != wanted )
    {
        if ( GUCEF_NULL == best && wanted > CoarseMapSize )
            GetTier( k, CoarseMapSize, true, true );
        GetTier( k, wanted, true, true )->SetLastFrame( m_frame );
    }
    if ( GUCEF_NULL == best )
        return false;
    best->SetLastFrame( m_frame );

    // better: the size wanted, or more than the caller has below it
    const bool better = 0 == haveFaceSize || best->GetSize() == wanted || best->GetSize() > haveFaceSize;
    if ( !better || best->GetSize() == haveFaceSize )
        return false;
    maps = best->GetPackedMaps();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::Prebake( UInt32 kind, Float64 radius, bool gpu )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( kind >= m_kinds.size() || !( radius > 0.0 ) || m_workers.empty() )
        return;
    CTier* tier = GetTier( *m_kinds[ kind ], GetWantedMapSize( radius ), true, gpu );
    tier->SetLastFrame( m_frame );
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::EndFrame( UInt32 frames )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++m_frame;
    for ( TSpheres::iterator i = m_spheres.begin(); i != m_spheres.end(); )
    {
        CSphereEntry* s = (*i).second;
        if ( m_frame - s->GetLastFrame() <= frames )
        {
            ++i;
            continue;
        }
        if ( s->IsBusy() )
        {
            s->SetForgotten( true );           // the workers delete it when its picture is done
            m_forgotten.insert( s );
        }
        else
            GUCEF_DELETE s;
        m_spheres.erase( i++ );
    }
    DropTiersOverBudget();
}

/*-------------------------------------------------------------------------*/

void
CSphereRenderQueue::DropTiersOverBudget( void )
{GUCEF_TRACE;

    while ( m_mapBytes > m_mapBudget )
    {
        // the map unused for the longest time; one that bakes or is drawn from stays, as does one used this frame
        CKind* owner = GUCEF_NULL;
        size_t index = 0;
        for ( size_t k=0; k<m_kinds.size(); ++k )
            for ( size_t t=0; t<m_kinds[ k ]->GetTiers().size(); ++t )
            {
                const CTier* tier = m_kinds[ k ]->GetTiers()[ t ];
                if ( 0 != tier->GetTasksLeft() || 0 != tier->GetUsers() || tier->GetLastFrame() + 1 >= m_frame )
                    continue;           // tasks still write it, pictures are made from it, or it is in use
                if ( GUCEF_NULL == owner || tier->GetLastFrame() < owner->GetTiers()[ index ]->GetLastFrame() )
                {
                    owner = m_kinds[ k ];
                    index = t;
                }
            }
        if ( GUCEF_NULL == owner )
            return;
        CTier* tier = owner->GetTiers()[ index ];
        m_mapBytes -= tier->GetBytes();
        owner->GetTiers().erase( owner->GetTiers().begin() + index );
        GUCEF_DELETE tier;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::IsIdle( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return 0 == m_running && m_renderNext >= m_renderTasks.size() && m_bakeNext >= m_bakeTasks.size();
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::WaitUntilIdle( UInt32 ms ) const
{GUCEF_TRACE;

    for ( UInt32 waited=0; ; ++waited )
    {
        if ( IsIdle() )
            return true;
        if ( waited >= ms )
            return false;
        MT::PrecisionDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSphereRenderQueue::RunTask( CFieldGraph::CScratch& scratch )
{GUCEF_TRACE;

    if ( 0 != m_work.WaitOrTimeout( 100 ) )
    {
        MT::CScopeMutex lock( m_lock );
        return !m_stopping;
    }

    CTask task;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_stopping )
            return false;
        if ( m_renderNext < m_renderTasks.size() )
        {
            task = m_renderTasks[ m_renderNext++ ];
            if ( m_renderNext >= m_renderTasks.size() )
            {
                m_renderTasks.clear();
                m_renderNext = 0;
            }
        }
        else if ( m_bakeNext < m_bakeTasks.size() )
        {
            task = m_bakeTasks[ m_bakeNext++ ];
            if ( m_bakeNext >= m_bakeTasks.size() )
            {
                m_bakeTasks.clear();
                m_bakeNext = 0;
            }
        }
        else
            return true;
        ++m_running;
    }

    // the work itself, without the lock: the parts of a sphere or a map that a task writes belong to that task alone
    bool ok = true;
    CSphereGpuMaps packed;
    if ( TASK_BAKE == task.GetType() )
    {
        ok = task.GetTier()->GetMap().BakeRows( task.GetTier()->GetKind()->GetShader().GetGraph(), task.GetFace(), task.GetFirst(), task.GetFirst() + task.GetCount(), scratch );
    }
    else
    if ( TASK_PACK == task.GetType() )
    {
        // the map is baked and only read from now on, until this task is done
        ok = task.GetTier()->GetKind()->GetShader().PackGpuMaps( task.GetTier()->GetMap(), packed );
    }
    else
    {
        CSphereEntry& s = *task.GetSphere();
        const CSphereShader& shader = s.GetJobTier()->GetKind()->GetShader();
        const CSphereMap* map = 0 == s.GetJobTier()->GetMap().GetFaceSize() ? GUCEF_NULL : &s.GetJobTier()->GetMap();
        if ( TASK_SURFACE == task.GetType() )
        {
            ok = shader.BakeSurfaceRows( map, s.GetInstance(), s.GetJobRadius(), s.GetSurface(), task.GetFirst(), task.GetCount() );
        }
        else
        if ( TASK_PREPARE == task.GetType() )
        {
            if ( s.IsJobFast() )
                ok = shader.PrepareFast( s.GetInstance(), s.GetJobRadius(), s.GetJobTurn(), s.AreJobLightsOn(), GetSupersamplingFor( s.GetJobRadius() ), s.GetSurface(), s.GetFrame() );
            else
                ok = shader.Prepare( s.GetInstance(), s.GetJobRadius(), s.GetJobTurn(), s.AreJobLightsOn(), GetSupersamplingFor( s.GetJobRadius() ), s.GetFrame() );
            if ( ok )
                s.GetWork().resize( (size_t) s.GetFrame().GetSize() * s.GetFrame().GetSize() * 4 );
        }
        else
        {
            const UInt32 offset = task.GetFirst() * s.GetFrame().GetSize() * 4;
            if ( s.IsJobFast() )
                ok = shader.RenderRowsFast( s.GetSurface(), s.GetFrame(), task.GetFirst(), task.GetCount(), &s.GetWork()[ offset ] );
            else
                ok = shader.RenderRows( map, s.GetFrame(), task.GetFirst(), task.GetCount(), &s.GetWork()[ offset ] );
        }
    }

    MT::CScopeMutex lock( m_lock );
    --m_running;
    if ( TASK_BAKE == task.GetType() )
    {
        CTier& tier = *task.GetTier();
        if ( !ok && !tier.IsFailed() )
        {
            tier.SetFailed( true );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:SphereRenderQueue: Cannot bake a map of " << tier.GetSize() );
        }
        tier.SetTasksLeft( tier.GetTasksLeft() - 1 );
        if ( 0 == tier.GetTasksLeft() && !tier.IsFailed() )
        {
            tier.SetReady( true );
            if ( tier.IsWantedByGpu() )
                QueuePack( tier );
        }
        return !m_stopping;
    }
    if ( TASK_PACK == task.GetType() )
    {
        CTier& tier = *task.GetTier();
        tier.SetTasksLeft( tier.GetTasksLeft() - 1 );
        tier.SetPacking( false );
        if ( !ok )
        {
            tier.SetPackFailed( true );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:SphereRenderQueue: Cannot pack a map of " << tier.GetSize() << " for the GPU" );
            return !m_stopping;
        }
        tier.SetPackedMaps( packed );
        tier.SetPacked( true );
        if ( !tier.IsWantedByCpu() && 0 == tier.GetUsers() && 0 == tier.GetTasksLeft() )
        {
            // made for the GPU alone: the map itself is not needed any more
            tier.GetMap().Clear();
            tier.SetReady( false );
        }
        UpdateTierBytes( tier );
        return !m_stopping;
    }

    CSphereEntry* s = task.GetSphere();
    bool finished = false;
    if ( TASK_SURFACE == task.GetType() )
    {
        if ( !ok )
            s->SetSurfaceOk( false );
        s->SetBandsLeft( s->GetBandsLeft() - 1 );
        if ( 0 == s->GetBandsLeft() )
        {
            finished = true;
            s->SetSurfaceReady( s->IsSurfaceOk() );
            if ( !s->IsSurfaceOk() )
            {
                s->SetSurfaceFailed( true );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VectorGfx:SphereRenderQueue: Cannot bake the surface of a sphere, it is drawn the other way" );
            }
        }
    }
    else
    if ( TASK_PREPARE == task.GetType() )
    {
        if ( ok )
        {
            // the rows in bands, about two per thread
            const UInt32 size = s->GetFrame().GetSize();
            const UInt32 threads = m_workers.empty() ? 1 : (UInt32) m_workers.size();
            UInt32 band = ( size + 2 * threads - 1 ) / ( 2 * threads );
            if ( band < 8 )
                band = 8;
            s->SetBandsLeft( 0 );
            for ( UInt32 first=0; first<size; first+=band )
            {
                CTask rows;
                rows.SetType( TASK_RENDER );
                rows.SetSphere( s );
                rows.SetFirst( first );
                rows.SetCount( first + band <= size ? band : size - first );
                m_renderTasks.push_back( rows );
                s->SetBandsLeft( s->GetBandsLeft() + 1 );
                m_work.Post();
            }
            finished = 0 == s->GetBandsLeft();
        }
        else
            finished = true;
    }
    else
    {
        s->SetBandsLeft( s->GetBandsLeft() - 1 );
        if ( 0 == s->GetBandsLeft() )
        {
            finished = true;
            // the new picture
            s->GetDone().GetPixels().swap( s->GetWork() );
            s->GetDone().SetSize( s->GetFrame().GetSize() );
            s->GetDone().SetCentre( s->GetFrame().GetCentre() );
            s->GetDone().SetRadius( s->GetJobRadius() );
            s->GetDone().SetTurn( s->GetJobTurn() );
            s->GetDone().SetLightsOn( s->AreJobLightsOn() );
            s->GetDone().SetKind( s->GetKind() );
            s->GetDone().SetSeed( s->GetSeed() );
            s->GetDone().SetMapSize( s->IsJobFast() ? s->GetSurfaceTier() : s->GetJobTier()->GetSize() );
            s->SetDoneFast( s->IsJobFast() );
            s->SetSerials( s->GetSerials() + 1 );
            if ( 0 == s->GetSerials() )
                s->SetSerials( 1 );
            s->GetDone().SetSerial( s->GetSerials() );
        }
    }
    if ( finished )
    {
        if ( GUCEF_NULL != s->GetJobTier() )
            s->GetJobTier()->SetUsers( s->GetJobTier()->GetUsers() - 1 );
        s->SetJobTier( GUCEF_NULL );
        s->SetBusy( false );
        if ( s->IsForgotten() )
        {
            m_forgotten.erase( s );
            GUCEF_DELETE s;
        }
    }
    return !m_stopping;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
