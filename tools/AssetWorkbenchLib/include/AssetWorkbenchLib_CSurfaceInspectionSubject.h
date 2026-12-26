/*
 *  AssetWorkbenchLib: which two models a surface inspection compares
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace ASSETCONVERTER { class CPackBuildPlan; class CPackBuildStep; }

namespace ASSETWORKBENCH {

class CPackProjectSession;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What CWorkbenchSurfaceInspection inspects: a model, the result of its conversion when there is one, and the item of the pack project that it
 *  belongs to, which has the importance of its parts.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfaceInspectionSubject
{
    public:

    CSurfaceInspectionSubject( void );

    /** The VFS path of the model */
    const CORE::CString& GetSource( void ) const { return m_source; }
    void SetSource( const CORE::CString& vfsPath ) { m_source = vfsPath; }

    /** The VFS path of the converted model; empty without one */
    const CORE::CString& GetResult( void ) const { return m_result; }

    /** The folder of the intermediate that the result is in, and the asset that was converted there */
    const CORE::CString& GetResultFolder( void ) const { return m_resultFolder; }
    const CORE::CString& GetAssetPath( void ) const { return m_assetPath; }
    void SetResult( const CORE::CString& vfsPath, const CORE::CString& intermediateVfsFolder, const CORE::CString& assetPath );

    /** The item of the open pack project; empty for none */
    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** The texels per metre that the bake was to have; 0 when that is not known */
    Float32 GetWantedDensity( void ) const { return m_wantedDensity; }
    void SetWantedDensity( Float32 value ) { m_wantedDensity = value; }

    bool operator==( const CSurfaceInspectionSubject& other ) const;
    bool operator!=( const CSurfaceInspectionSubject& other ) const;

    /** The model of an item with what its conversion for the variant made; false with the reason when the item has no source here */
    static bool MakeOfItem( const CPackProjectSession& session, const CORE::CString& itemId, const CORE::CString& variant, CSurfaceInspectionSubject& subject, CORE::CString& reason );

    /** The first item of the project that has the file as its source; empty for none */
    static CORE::CString FindItemOfSource( const CPackProjectSession& session, const CORE::CString& vfsPath );

    /** The step that converts the source of the item for the variant (empty for any); one whose result is there goes before others. GUCEF_NULL for none */
    static const ASSETCONVERTER::CPackBuildStep* FindConversion( const ASSETCONVERTER::CPackBuildPlan& plan, const CORE::CString& itemId, const CORE::CString& variant );

    private:

    CORE::CString m_source;
    CORE::CString m_result;
    CORE::CString m_resultFolder;
    CORE::CString m_assetPath;
    CORE::CString m_itemId;
    Float32 m_wantedDensity;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONSUBJECT_H ? */
