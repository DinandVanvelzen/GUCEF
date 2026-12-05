/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#define GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#include "gucefANIMATION_CAnimationClipInfo.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPINFO_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPINFO_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#include "gucefANIMATION_CIAnimationCodec.h"
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H
#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The codec "gucanim": binary clips (.gucanim), little endian, chunked (see CAnimationChunkWriter), magic "GUCANIM\0",
 *  version 1.0:
 *
 *      INFO   clip info; strings are indices into STRS                                       (required)
 *      STRS   UInt32 count, then per string UInt32 byte length and the UTF-8 bytes           (required)
 *      TDIR   UInt32 count, then per track 32 bytes: UInt8 target kind (bone, role, curve),
 *             UInt8 channel, UInt8 encoding, UInt8 value format, UInt32 target string,
 *             Int32 chain sample, UInt32 key count, UInt32 data offset, UInt32 data size,
 *             Float32 frame rate, UInt8 pre wrap, UInt8 post wrap, UInt16 reserved           (required)
 *      DATA   key data in blocks starting at multiples of 16, in directory order: key times (keyed tracks),
 *             values, in and out tangents (cubic), tangent modes (cubic scalar curves)      (required)
 *      ROOT   UInt32 flags, Float32 rate, UInt32 count, then the sample arrays of the flags
 *      EVNT   UInt32 count, then per event Float32 time, UInt32 name, Int32, Float32,
 *             UInt32 string payload (0xFFFFFFFF none)
 *      SYNC   UInt32 count, then per marker Float32 time, UInt32 name
 *      CHAI   UInt32 count, then per chain UInt32 role, UInt32 samples, the arc fractions
 *      TAGS   UInt32 count, then the tag strings
 *      PROV   UInt32 licence, UInt32 source
 *      META   the extras of the clip as UTF-8 JSON (needs the data store codec "json")
 *
 *  Value formats of DATA: Float32; for uniform rotation tracks Pack48 (CQuaternionPacking, 6 bytes per key,
 *  renormalised on load); for uniform translation and scale tracks CFloat16 relative to a centre and half extent per
 *  component (3 + 3 Float32 ahead of the values). Quantised data is decoded to Float32 on load. Cubic and keyed
 *  tracks are stored as Float32.
 *
 *  Chunks this version does not know are kept in the clip when they are optional and written back; a required unknown
 *  chunk, another major version, a CRC that does not match or any offset, size or count that does not fit the file
 *  refuses the file with a reason. Strings referenced from kept chunks are not tracked.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CGucAnimBinaryCodec : public CIAnimationCodec
{
    public:

    static const char* const TypeName;

    /** Without a leading dot */
    static const char* const FileExtension;

    /** CAnimationChunkWriter::MagicSize bytes */
    static const char* const Magic;

    static const UInt16 VersionMajor = 1;
    static const UInt16 VersionMinor = 0;

    enum EValueFormat
    {
        VALUEFORMAT_FLOAT32 = 0     ,
        VALUEFORMAT_PACK48          ,
        VALUEFORMAT_FLOAT16         ,

        VALUEFORMAT_COUNT
    };

    enum EFileFlag
    {
        FILEFLAG_ROLE_SPACE = 0x01      ,
        FILEFLAG_ADDITIVE = 0x02        ,
        FILEFLAG_ROOT_MOTION = 0x04
    };

    CGucAnimBinaryCodec( void );

    virtual ~CGucAnimBinaryCodec() GUCEF_VIRTUAL_OVERRIDE;

    /** Whether uniform rotation tracks are written as Pack48 (the default) or as Float32 */
    void SetPackSampledRotations( bool pack );

    bool GetPackSampledRotations( void ) const;

    /** Whether uniform translation and scale tracks are written as half floats with a range per track; off by default */
    void SetUseHalfFloatVectors( bool useHalfFloats );

    bool GetUseHalfFloatVectors( void ) const;

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanHandle( TAnimationDefinitionKind kind ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanRead( const void* header, UInt32 headerSize ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads everything from the current position to the end of 'in' */
    virtual bool ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The file of a clip, replacing the content of 'out'. False, with a reason, for an invalid clip */
    bool WriteClipToBuffer( const CAnimationClip& clip, CORE::CDynamicBuffer& out, CORE::CString& reason ) const;

    /** Reads a whole file. False, with a reason and leaving 'clip' unchanged, when it is refused */
    bool ReadClipFromMemory( const void* data, UInt32 size, CAnimationClip& clip, CORE::CString& reason ) const;

    /**
     *  What a clip is without its keys, for listing many files: from the file that is all of 'in' only the header, the
     *  chunk table, the chunks INFO, STRS, TAGS and PROV and the flags word of ROOT are read. The header, the table and the
     *  chunks read whole are checked as for a whole file; the other chunks are not touched, so a file that is accepted here
     *  can still be refused when it is read whole.
     *
     *  @param fileFlags          receives the EFileFlag bits of the header
     *  @param rootMotionFlags    receives the CRootMotionTrack::ROOTMOTIONFLAG_* bits of the root motion, 0 without
     */
    bool ReadClipInfo( CORE::CIOAccess& in, CAnimationClipInfo& info, UInt32& fileFlags, UInt32& rootMotionFlags, CORE::CString& reason ) const;

    private:

    bool m_packSampledRotations;
    bool m_useHalfFloatVectors;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H ? */
