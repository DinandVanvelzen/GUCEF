/*
 *  assetpluginUNREAL: Reads the landscape actors of an editor package: components, heightmaps and weightmaps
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#include "assetpluginUNREAL_CUnrealLandscapeSection.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPESECTION_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reads a Landscape, LandscapeStreamingProxy or LandscapeProxy export into a CUnrealLandscapeSection: the properties of the
 *  actor and of its root component, and per LandscapeComponent (the LandscapeComponents of the actor, else the LandscapeComponent
 *  exports below it) the 16 bit heights of its block of the heightmap texture and the weight of each allocated layer from its
 *  weightmap textures. The textures are decoded once per export through CUnrealTextureConverter::ConvertWithPixels.
 *
 *  A component is a block of (subsectionSizeQuads + 1) * numSubsections texels square. Neighbouring subsections both store the
 *  vertices of their shared edge; the vertex at component-local quad qx reads texel sx * (S + 1) + qx - sx * S of its block with
 *  sx = ( qx - 1 ) / S limited to numSubsections - 1 (sx = 0 for qx = 0): the shared edge is read from the first of the two
 *  subsections.
 *
 *  A component whose heightmap cannot be decoded is left out with a note. A texture that needs the Oodle tool when the provider
 *  has none ends the read with the error of the converter.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLandscapeReader
{
    public:

    CUnrealLandscapeReader( void );

    /** Whether the class name is one of an actor that holds landscape components: Landscape, LandscapeStreamingProxy, LandscapeProxy */
    static bool IsLandscapeActorClass( const CORE::CString& className );

    /**
     *  Reads the actor export 'actorExport' (index into the export table) into 'out'. 'provider' decodes Oodle payloads (may be
     *  NULL), 'cancellation' is checked between textures (may be NULL).
     */
    bool Read( CUnrealPackage& package                                  ,
               UInt32 actorExport                                       ,
               CIUnrealOodleProvider* provider                          ,
               const ASSETCONVERTER::CConversionReport* cancellation    ,
               CUnrealLandscapeSection& out                             );

    const CORE::CString& GetError( void ) const;

    private:

    CUnrealLandscapeReader( const CUnrealLandscapeReader& src );            /**< not implemented */
    CUnrealLandscapeReader& operator=( const CUnrealLandscapeReader& src ); /**< not implemented */

    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H ? */
