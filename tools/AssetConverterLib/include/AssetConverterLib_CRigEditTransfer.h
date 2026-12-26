/*
 *  AssetConverterLib: builds a rig edit document that carries the rig of one scene onto another by closest point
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

#ifndef ASSETCONVERTERLIB_CRIGEDITTRANSFER_H
#define ASSETCONVERTERLIB_CRIGEDITTRANSFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#include "AssetConverterLib_CSkinWeightTransfer.h"
#define ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H
#endif /* ASSETCONVERTERLIB_CSKINWEIGHTTRANSFER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

class CAssetScene;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  "Copy weights from another asset" and "Edit on proxy": fills a rig edit document for a target scene with the
 *  skeleton and the skin weights of a skinned source scene. CRigEditApplier then applies it like any other document, so
 *  the cook is plain glTF data.
 *
 *  - Alignment: with 'fitBounds' the target is mapped onto the source by the uniform scale and offset that put the
 *    bounds of all target submeshes onto the bounds of the source submeshes of the skin (variants of one model);
 *    otherwise 'targetToSource' is used as given.
 *  - Bones: with 'copyBones' every joint of the source skin whose name the target scene does not have yet becomes an
 *    addBone operation, parents first; its parent is the nearest ancestor joint (none for a root joint: the applier
 *    hangs it below the root joint it creates for an unrigged scene). The bind is the source bind carried into target
 *    space (source-to-target times the inverse of the inverse bind matrix): a uniform scale ends up in the binds, so the
 *    local transforms between joints stay those of the source.
 *  - Weights: one setWeights operation per target submesh, its weight set made by CSkinWeightTransfer from the surfaces
 *    of every submesh the source skin deforms, with "method": "closestPoint" and the source asset as "source".
 *  - Edit on proxy: the source is the low-poly proxy with its own document applied (CRigEditApplier), the target the
 *    high-poly variant; the result replaces the proxy document for the high-poly asset.
 *  - The base of the document is the target scene (SetBase with 'targetSourceSha256').
 *  Runs on the calling thread; on meshes of several hundred thousand vertices it takes seconds, so run it as a task of the task
 *  manager from the workbench (the cancellation check and progress report go to CSkinWeightTransfer).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CRigEditTransfer
{
    public:

    typedef CSkinWeightTransfer::TMatrix TMatrix;

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        CSkinWeightTransfer::SSettings weights;
        bool fitBounds;                 /**< align by the bounds (true by default), else use targetToSource */
        TMatrix targetToSource;         /**< identity by default */
        bool copyBones;                 /**< add the joints the target does not have (true by default) */
        CORE::CString sourceAsset;      /**< recorded as "source" in the setWeights operations */
        CORE::CString targetSourceSha256;

        SSettings( void );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SResult
    {
        public:

        TMatrix targetToSource;         /**< the alignment used */
        UInt32 bonesAdded;
        UInt32 bonesExisting;           /**< source joints the target already has (by name) */
        UInt32 weightSetCount;
        UInt32 targetVertexCount;
        UInt32 listedVertexCount;
        Float64 meanDistance;           /**< over all listed vertices, in source space */
        Float64 maxDistance;
        CORE::CString problem;

        SResult( void );
    };

    CRigEditTransfer( void );

    /** Cancellation check and progress report of the weight transfer, both optional */
    void SetControl( CSkinWeightTransfer::TCancellationCheck check, CSkinWeightTransfer::TProgressReport progress, void* context );

    /**
     *  Fills 'document' (cleared first) for 'target' from skin 'sourceSkin' of 'source' (see the class comment); false
     *  with the reason in result.problem for a missing skin, a skin that deforms no submesh, or a cancelled transfer.
     */
    bool Build( const CAssetScene& source, Int32 sourceSkin, const CAssetScene& target, const SSettings& settings,
                CRigEditDocument& document, SResult& result );

    private:

    CRigEditTransfer( const CRigEditTransfer& src );            /**< not implemented */
    CRigEditTransfer& operator=( const CRigEditTransfer& src ); /**< not implemented */

    CSkinWeightTransfer m_transfer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CRIGEDITTRANSFER_H ? */
