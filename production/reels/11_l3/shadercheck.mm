#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
int main(){@autoreleasepool{auto d=MTLCreateSystemDefaultDevice(); NSError* err=nil; NSMutableString* code=[NSMutableString string];
for(NSString*f in @[@"common.h",@"core.metal",@"river.metal",@"grade.metal"])[code appendString:[NSString stringWithContentsOfFile:[@"src/render/" stringByAppendingString:f] encoding:NSUTF8StringEncoding error:&err]];
[code writeToFile:@"cache/lib.metal" atomically:YES encoding:NSUTF8StringEncoding error:&err];
auto lib=[d newLibraryWithSource:code options:nil error:&err]; if (err)fprintf(stderr,"%s\n",err.localizedDescription.UTF8String); if(lib)NSLog(@"%@ %@",d.name,lib.functionNames);return lib?0:1;}}
