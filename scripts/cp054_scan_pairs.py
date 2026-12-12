import ctypes as c,pathlib,csv,hashlib,collections,sys
r=pathlib.Path('/tmp/cp054'); l=c.CDLL('libarchive.so.13'); p=c.c_void_p
for n,args,rest in [('archive_read_new',[],p),('archive_read_support_filter_all',[p],c.c_int),('archive_read_support_format_all',[p],c.c_int),('archive_read_open_filename',[p,c.c_char_p,c.c_size_t],c.c_int),('archive_read_next_header',[p,c.POINTER(p)],c.c_int),('archive_entry_pathname',[p],c.c_char_p),('archive_read_data',[p,p,c.c_size_t],c.c_ssize_t),('archive_read_free',[p],c.c_int)]:
 f=getattr(l,n);f.argtypes=args;f.restype=rest
rows={x['sha256']:x for x in csv.DictReader(open(r/'CipherNES/docs/ROM_STATUS.csv'))}; queued={x['sha256'] for x in csv.DictReader(open(r/'base/CP053_REMAINING_PAIR_QUEUE.csv'))}; buf=c.create_string_buffer(65536); out=r/'hashroms';out.mkdir(exist_ok=True); pairs=[]; seen=set()
for path in sys.argv[1:]:
 a=l.archive_read_new();l.archive_read_support_filter_all(a);l.archive_read_support_format_all(a);assert l.archive_read_open_filename(a,path.encode(),10240)==0; e=p(); matches=collections.defaultdict(list); found=0
 while l.archive_read_next_header(a,c.byref(e))==0:
  name=l.archive_entry_pathname(e).decode('utf8',errors='replace');
  if not name.lower().endswith('.nes'):continue
  data=bytearray()
  while True:
   k=l.archive_read_data(a,buf,len(buf));assert k>=0
   if not k:break
   data.extend(buf.raw[:k])
  h=hashlib.sha256(data).hexdigest(); row=rows.get(h)
  if not row:continue
  found+=1;seen.add(h)
  if row['status']=='INCONCLUSIVE' and h not in queued:(out/(h+'.nes')).write_bytes(data)
  if data[:4]!=b'NES\x1a' or data[7]&12==8:continue
  n=16+data[4]*16384+data[5]*8192+(512 if data[6]&4 else 0)
  if len(data)<n or not data[4]:continue
  key=(n,hashlib.sha256(data[:n]).hexdigest());matches[key].append((h,len(data),name))
 l.archive_read_free(a)
 for (n,h0),lst in matches.items():
  refs=[x for x in lst if rows[x[0]]['status']=='PASS']; origs=[x for x in lst if rows[x[0]]['status']=='INCONCLUSIVE' and x[0] not in queued]
  if refs and origs:
   ref=min(refs,key=lambda x:x[1]);
   for orig in origs:
    x=rows[orig[0]];pairs.append(dict(stable_id=x['stable_id'],original_filename=x['original_filename'],sha256=orig[0],reference_id=rows[ref[0]]['stable_id'],reference_sha256=ref[0],declared_image_bytes=n,declared_image_sha256=h0,trailing_bytes=orig[1]-n,test_state='NEW_QUEUE',current_status='INCONCLUSIVE',archive=path))
 print(path,found,'pairs cumulative',len(pairs),flush=True)
with open(r/'newpairs.csv','w') as f:
 if pairs:w=csv.DictWriter(f,fieldnames=pairs[0].keys());w.writeheader();w.writerows(pairs)
print('unique indexed',len(seen),'new pairs',len(pairs))
