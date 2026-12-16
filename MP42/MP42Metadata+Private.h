//
//  MP42Metadata+Private.h
//  MP42Foundation
//
//  Created by Damiano Galassi on 19/09/15.
//  Copyright © 2022 Damiano Galassi. All rights reserved.
//

NS_ASSUME_NONNULL_BEGIN

@interface MP42Metadata (Private)

- (instancetype)initWithFileHandle:(MP42FileHandle)fileHandle;
- (BOOL)writeMetadataWithFileHandle:(MP42FileHandle)fileHandle;

- (void)readQuickTimeUserDataFromURL:(NSURL *)url;
- (BOOL)writeQuickTimeUserDataToURL:(NSURL *)url error:(NSError * _Nullable __autoreleasing * _Nullable)error;

- (void)mergeFreeformMetadata:(MP42Metadata *)metadata overwrite:(BOOL)overwrite;

@end

NS_ASSUME_NONNULL_END
