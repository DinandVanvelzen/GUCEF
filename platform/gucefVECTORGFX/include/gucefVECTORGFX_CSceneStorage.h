/*
 *  gucefVECTORGFX: the file form of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENESTORAGE_H
#define GUCEF_VECTORGFX_CSCENESTORAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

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

class CSceneDocument;
class CSceneElement;
class CSceneValue;

/*-------------------------------------------------------------------------*/

/**
 *  The file form of a board: JSON, "format": "gupboard", with the elements in the order of their ids. Elements of unknown
 *  types, unknown zones and unknown members are kept. A document inside another one uses the same tree without the head.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneStorage
{
    public:

    static const CORE::CString FormatName;
    static const UInt32 FormatVersion = 1;
    static const CORE::CString FileExtension;

    static bool ToNode( const CSceneDocument& document, CORE::CDataNode& node );

    static bool FromNode( const CORE::CDataNode& node, CSceneDocument& document, CORE::CString& reason );

    static bool WriteElement( const CSceneElement& element, CORE::CDataNode& node );

    static bool ReadElement( const CORE::CDataNode& node, CSceneElement& element, CORE::CString& reason );

    /** As the attribute 'name' with "<name>Type", or as a child for a node; nothing for a value of the type none */
    static bool WriteValue( const CSceneValue& value, const CORE::CString& name, CORE::CDataNode& node );

    /** A value of the type none when there is nothing of the name */
    static bool ReadValue( const CORE::CDataNode& node, const CORE::CString& name, CSceneValue& value );

    /** The JSON text of a tree and back, with the codec plugin that is loaded for JSON */
    static bool ToJson( const CORE::CDataNode& node, CORE::CString& text );

    static bool FromJson( const CORE::CString& text, CORE::CDataNode& node );

    static bool Save( const CORE::CString& vfsPath, const CSceneDocument& document );

    static bool Load( const CORE::CString& vfsPath, CSceneDocument& document, CORE::CString& reason );

    private:

    CSceneStorage( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENESTORAGE_H ? */
