#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
int main(){@autoreleasepool{auto d=MTLCreateSystemDefaultDevice(); NSLog(@"%@ working set %.2fGB, ray tracing %d",d.name,d.recommendedMaxWorkingSetSize/1e9,d.supportsRaytracing); NSError* err=nil; auto lib=[d newLibraryWithSource:@"#include <metal_stdlib>\n using namespace metal; kernel void main0(device float &q[[buffer(0)]]) {q=1.0f;}" options:nil error:&err]; NSLog(@"library %@ err %@",lib,err); return lib?0:1;}}
