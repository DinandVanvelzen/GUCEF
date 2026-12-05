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

#ifndef GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H
#define GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

#ifndef GUCEF_ANIMATION_CIANIMATIONCODEC_H
#include "gucefANIMATION_CIAnimationCodec.h"
#define GUCEF_ANIMATION_CIANIMATIONCODEC_H
#endif /* GUCEF_ANIMATION_CIANIMATIONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#include "gucefANIMATION_CGucAnimBinaryCodec.h"
#define GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H
#endif /* GUCEF_ANIMATION_CGUCANIMBINARYCODEC_H ? */

#ifndef GUCEF_ANIMATION_CGUCANIMJSONCODEC_H
#include "gucefANIMATION_CGucAnimJsonCodec.h"
#define GUCEF_ANIMATION_CGUCANIMJSONCODEC_H
#endif /* GUCEF_ANIMATION_CGUCANIMJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CGUCSKELJSONCODEC_H
#include "gucefANIMATION_CGucSkelJsonCodec.h"
#define GUCEF_ANIMATION_CGUCSKELJSONCODEC_H
#endif /* GUCEF_ANIMATION_CGUCSKELJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H
#include "gucefANIMATION_CRigProfileJsonCodec.h"
#define GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H
#endif /* GUCEF_ANIMATION_CRIGPROFILEJSONCODEC_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H
#include "gucefANIMATION_CRigMappingJsonCodec.h"
#define GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H
#endif /* GUCEF_ANIMATION_CRIGMAPPINGJSONCODEC_H ? */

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
 *  The animation codecs by type name: an abstract factory of CIAnimationCodec with the file extensions of every type.
 *  A codec is selected for data by its first bytes and otherwise by the file extension. The built-in codecs
 *  "gucanim" (binary clips), "gucanim-json" (clips), "gucskel-json" (skeletons), "rigprofile-json" (rig profiles),
 *  "rigmap-json" (rig mappings) and "animgraph-json" (animation graphs) are registered from the start;
 *  plugins register a factory of their own. The module's registry is owned by CAnimationGlobal. Thread-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationCodecRegistry
{
    public:

    typedef CORE::CTAbstractFactory< CORE::CString, CIAnimationCodec, MT::CMutex > TCodecAbstractFactory;
    typedef TCodecAbstractFactory::TFactory TCodecFactory;
    typedef TCodecAbstractFactory::TProductPtr TCodecPtr;

    /** The number of leading bytes of a file that is enough for the selection */
    static const UInt32 HeaderProbeSize = 4096;

    CAnimationCodecRegistry( void );

    ~CAnimationCodecRegistry();

    /**
     *  Adds a codec type, or replaces the one of that name. The factory stays owned by the caller and must outlive the
     *  registration.
     *
     *  @param extensions    file extensions without a leading dot, may hold dots ("gucanim.json")
     */
    bool RegisterCodec( const CORE::CString& typeName, TCodecFactory& factory, const CORE::CString::StringSet& extensions );

    void UnregisterCodec( const CORE::CString& typeName );

    bool IsRegistered( const CORE::CString& typeName ) const;

    void ObtainTypeNames( CORE::CString::StringSet& typeNames ) const;

    /** A new codec of the type, a NULL pointer when the type is not registered */
    TCodecPtr CreateCodec( const CORE::CString& typeName ) const;

    /** The type of a codec of the kind that recognises the first bytes of the data */
    bool TryGetTypeByHeader( const void* header, UInt32 headerSize, TAnimationDefinitionKind kind, CORE::CString& typeName ) const;

    /** The type of a codec of the kind for the extension of the path, the longest matching extension winning; case does not matter */
    bool TryGetTypeByPath( const CORE::CString& path, TAnimationDefinitionKind kind, CORE::CString& typeName ) const;

    /** The codec to read data with: by the first bytes, else by the path. A NULL pointer when neither matches */
    TCodecPtr CreateCodecForReading( const void* header, UInt32 headerSize, const CORE::CString& path, TAnimationDefinitionKind kind ) const;

    private:

    CAnimationCodecRegistry( const CAnimationCodecRegistry& src );              /**< not implemented */
    CAnimationCodecRegistry& operator=( const CAnimationCodecRegistry& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString::StringSet > TExtensionMap;

    CORE::CTFactory< CIAnimationCodec, CGucAnimBinaryCodec, MT::CMutex > m_gucAnimFactory;
    CORE::CTFactory< CIAnimationCodec, CGucAnimJsonCodec, MT::CMutex > m_gucAnimJsonFactory;
    CORE::CTFactory< CIAnimationCodec, CGucSkelJsonCodec, MT::CMutex > m_gucSkelJsonFactory;
    CORE::CTFactory< CIAnimationCodec, CRigProfileJsonCodec, MT::CMutex > m_rigProfileJsonFactory;
    CORE::CTFactory< CIAnimationCodec, CRigMappingJsonCodec, MT::CMutex > m_rigMappingJsonFactory;
    mutable TCodecAbstractFactory m_factory;
    mutable MT::CMutex m_lock;
    TExtensionMap m_extensions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCODECREGISTRY_H ? */
