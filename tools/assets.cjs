const fs=require('node:fs'),z=require('node:zlib'),assert=require('node:assert/strict')
const originals=require('./frames.json')
const originalNames=["Obsidian","Pearl","Snow","Ivory","Ink","Porcelain","Graphite","Champagne","Midnight","Classic","Walnut"]
assert.equal(originals.length,originalNames.length)
const byName=new Map(originalNames.map((name,i)=>[name, originals[i]]))
function solid(shade){
 const b=z.inflateSync(Buffer.from(originals[0],'base64'))
 b.fill(0,54,1078)
 b.fill(shade,58,61)
 for(let i=1078;i<b.length;i++)if(b[i])b[i]=1
 return z.deflateSync(b).toString('base64')
}
byName.set('Black',solid(0))
byName.set('White',solid(255))
const names=['Obsidian','Black','Ink','Midnight','Graphite','Walnut','Classic','Champagne','Ivory','Porcelain','Pearl','Snow','White']
assert.deepEqual(new Set(names),new Set(byName.keys()))
const data=names.map(name=>byName.get(name))
assert.equal(new Set(data).size,data.length)
const output=data.map((s,k)=>{
 const b=z.inflateSync(Buffer.from(s,'base64'))
 assert.equal(b.length,50230)
 assert.equal(b.toString('ascii',0,2),'BM')
 for(const [offset,val] of [[10,1078],[18,256],[22,192],[28,8],[30,0]])assert.equal(b.readUInt32LE(offset),val)
 for(let y=0;y<192;y++)for(let x=0;x<256;x++)
  assert.equal(b[1078+y*256+x]===0,x>=8&&x<248&&y>=16&&y<176)
 if(k===0){
  for(const [index,shade] of [[1,8],[2,24]])
   assert.deepEqual([...b.subarray(54+index*4,57+index*4)],[shade,shade,shade])
  for(let y=0;y<192;y++)for(let x=0;x<256;x++){
   const v=b[1078+y*256+x]
   if(v)assert.equal(v,x>=7&&x<=248&&y>=15&&y<=176?2:1)
  }
 }
 return '{'+b.join(',')+'}'
})
fs.writeFileSync('source/frames.h','#define FRAME_COUNT '+data.length+'\nstatic const char *const names[]={'+names.map(n=>JSON.stringify(n)).join(',')+'};\nstatic const unsigned char frames[FRAME_COUNT][50230]={\n'+output.join(',\n')+'\n};\n')
console.log('Verified borders:',names.join(', '))
fs.writeFileSync('icon.gif',Buffer.from('iVBORw0KGgoAAAANSUhEUgAAACAAAAAgCAYAAABzenr0AAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAAB1SURBVFhHY/g/wIABXYDeYNQBg8cBBQ0T6IqxOuDr1690wYPfAZKSBTTBw8sBDg8uoGB0eWx41AEUOQDdQkIYXf+oA4a+A9AxMRai41EHUNUB5OCh4wBaY5o74GxMDApGlx/+DiCEcTqAnhjDAQMFRh0w6gAAanbGofDdqjQAAAAASUVORK5CYII=','base64'))
